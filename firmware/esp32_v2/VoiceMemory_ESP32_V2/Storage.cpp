#include "Board.h"
#include "Storage.h"
#include <esp_partition.h>
#include <stddef.h>
namespace VoiceStorage {
namespace {
constexpr uint32_t Magic=0x564d3231, Format=1;
constexpr uint32_t Address=0x400000;
struct Header { uint32_t magic,format,slot,generation,length,payloadCrc,headerCrc; };
static_assert(sizeof(Header)==28,"header layout");
const esp_partition_t* part=nullptr;
uint32_t crcUpdate(uint32_t crc,const uint8_t* p,size_t n) {
  while(n--) { crc^=*p++; for(unsigned b=0;b<8;b++) crc=(crc>>1)^((crc&1)?0xedb88320UL:0); }
  return crc;
}
uint32_t crc(const void* p,size_t n) { return ~crcUpdate(0xffffffffUL,static_cast<const uint8_t*>(p),n); }
uint32_t offset(uint8_t slot,uint8_t bank) { return (2UL*slot+bank)*BankBytes; }
enum class Probe { Invalid, Valid, IoError };
bool readCrc(uint32_t pos,uint32_t count,uint32_t& result) {
  uint8_t buf[512]; uint32_t value=0xffffffffUL;
  while(count) {
    const size_t n=count>sizeof(buf)?sizeof(buf):count;
    if(esp_partition_read(part,pos,buf,n)!=ESP_OK) return false;
    value=crcUpdate(value,buf,n); pos+=n; count-=n;
    if((pos&0xfff)==0) yield();
  }
  result=~value; return true;
}
Probe probe(uint8_t slot,uint8_t bank,Header& h) {
  const uint32_t pos=offset(slot,bank);
  if(esp_partition_read(part,pos,&h,sizeof(h))!=ESP_OK) return Probe::IoError;
  if(h.magic!=Magic || h.format!=Format || h.slot!=slot || h.length==0 ||
     h.length>MaxSamples || crc(&h,offsetof(Header,headerCrc))!=h.headerCrc) return Probe::Invalid;
  uint32_t actual;
  if(!readCrc(pos+HeaderBytes,h.length,actual)) return Probe::IoError;
  return actual==h.payloadCrc ? Probe::Valid : Probe::Invalid;
}
// Modular generation comparison; normal successive saves differ by one.
bool newer(uint32_t a,uint32_t b) { const uint32_t d=a-b; return d!=0 && d<0x80000000UL; }
bool select(uint8_t slot,Header& h,int& bank) {
  if(!part || slot>=Slots) return false;
  Header a{},b{};
  const Probe pa=probe(slot,0,a),pb=probe(slot,1,b);
  if(pa==Probe::IoError || pb==Probe::IoError) return false;
  bank=-1;
  if(pa==Probe::Valid) { bank=0; h=a; }
  if(pb==Probe::Valid && (bank<0 || newer(b.generation,h.generation))) { bank=1; h=b; }
  return true;
}
}
bool begin() {
  part=nullptr;
  if(ESP.getFlashChipSize()!=Board::FLASH_EXPECTED) return false;
  const auto* p=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,static_cast<esp_partition_subtype_t>(0x40),"voice");
  if(!p || p->address!=Address || p->size!=RegionBytes || p->encrypted ||
     uint64_t(p->address)+p->size>ESP.getFlashChipSize()) return false;
  part=p; return true;
}
bool ready() { return part!=nullptr; }
bool info(uint8_t slot,Info& out) {
  out={}; Header h{}; int bank;
  if(!select(slot,h,bank)) return false;
  if(bank>=0) out={h.length,h.generation,true};
  return true;
}
bool load(uint8_t slot,uint8_t* dst,size_t capacity,uint32_t& count) {
  count=0; Header h{}; int bank;
  if(!dst || !select(slot,h,bank) || bank<0 || h.length>capacity) return false;
  if(esp_partition_read(part,offset(slot,bank)+HeaderBytes,dst,h.length)!=ESP_OK ||
     crc(dst,h.length)!=h.payloadCrc) return false;
  count=h.length; return true;
}
bool save(uint8_t slot,const uint8_t* src,uint32_t count) {
  if(!src || !count || count>MaxSamples) return false;
  Header old{}; int active;
  if(!select(slot,old,active)) return false;
  const uint8_t bank=active==0?1:0;
  const uint32_t pos=offset(slot,bank), eraseLen=HeaderBytes+((count+0xfff)&~0xfffUL);
  // Only erase the inactive bank. Header is published last after payload readback.
  if(eraseLen>BankBytes || esp_partition_erase_range(part,pos,eraseLen)!=ESP_OK) return false;
  Header h{Magic,Format,slot,active<0?1UL:old.generation+1UL,count,crc(src,count),0};
  if(esp_partition_write(part,pos+HeaderBytes,src,count)!=ESP_OK) return false;
  uint32_t actual;
  if(!readCrc(pos+HeaderBytes,count,actual) || actual!=h.payloadCrc) return false;
  h.headerCrc=crc(&h,offsetof(Header,headerCrc));
  if(esp_partition_write(part,pos,&h,sizeof(h))!=ESP_OK) return false;
  Header check{};
  return probe(slot,bank,check)==Probe::Valid && check.generation==h.generation;
}
bool prepare(Writer& w,uint8_t slot,uint32_t maxSamples,bool (*cancelled)()) {
  if(w.open || !maxSamples || maxSamples>MaxSamples) return false;
  Header old{}; int active;
  if(!select(slot,old,active)) return false;
  const uint8_t bank=active==0?1:0;
  const uint32_t pos=offset(slot,bank);
  const uint32_t eraseLen=HeaderBytes+((maxSamples+0xfff)&~0xfffUL);
  if(eraseLen>BankBytes) return false;
  for(uint32_t i=0;i<eraseLen;i+=0x1000) {
    if(cancelled&&cancelled())return false;
    if(esp_partition_erase_range(part,pos+i,0x1000)!=ESP_OK) return false;
    delay(1);
  }
  w=Writer{}; w.position=pos; w.limit=maxSamples;
  w.slot=slot; w.generation=active<0?1UL:old.generation+1UL; w.open=true;
  return true;
}
bool append(Writer& w,const uint8_t* src,size_t count) {
  if(!part || !w.open || !src || !count || w.count>w.limit || count>w.limit-w.count) return false;
  if(esp_partition_write(part,w.position+HeaderBytes+w.count,src,count)!=ESP_OK) { abort(w); return false; }
  w.crcState=crcUpdate(w.crcState,src,count); w.count+=count; return true;
}
void abort(Writer& w) { w=Writer{}; }
bool finish(Writer& w) {
  if(!part || !w.open || !w.count) { abort(w); return false; }
  Header h{Magic,Format,w.slot,w.generation,w.count,~w.crcState,0};
  uint32_t actual;
  if(!readCrc(w.position+HeaderBytes,w.count,actual) || actual!=h.payloadCrc) { abort(w); return false; }
  h.headerCrc=crc(&h,offsetof(Header,headerCrc));
  const uint32_t pos=w.position;
  if(esp_partition_write(part,pos,&h,sizeof(h))!=ESP_OK) { abort(w); return false; }
  Header check{};
  const bool ok=probe(w.slot,(pos/BankBytes)%2,check)==Probe::Valid && check.generation==h.generation;
  abort(w); return ok;
}
bool openRead(Reader& r,uint8_t slot) {
  r=Reader{}; Header h{}; int bank;
  if(!select(slot,h,bank) || bank<0) return false;
  r.position=offset(slot,bank)+HeaderBytes; r.count=h.length; r.open=true; return true;
}
bool read(Reader& r,uint8_t* dst,size_t capacity,size_t& count) {
  count=0;
  if(!part || !r.open || !dst || !capacity || r.cursor>r.count) return false;
  const size_t remaining=r.count-r.cursor;
  const size_t n=capacity<remaining?capacity:remaining;
  if(n && esp_partition_read(part,r.position+r.cursor,dst,n)!=ESP_OK) return false;
  r.cursor+=n; count=n; return true;
}
void closeRead(Reader& r) { r=Reader{}; }
}
