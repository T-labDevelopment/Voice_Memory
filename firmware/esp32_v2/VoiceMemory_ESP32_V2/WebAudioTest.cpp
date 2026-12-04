#include "WebAudioTest.h"
#if VM_WEB_AUDIO_TEST
#include "Board.h"
#include "Storage.h"
#include "Display.h"
#include "TestWav.h"
#include <WiFi.h>
#include <WebServer.h>
#include <esp_random.h>
#include <stdio.h>
namespace WebAudioTest {
namespace {
constexpr char Ssid[]="VoiceMemory-Test";
WebServer server(80);
bool running=false;
char password[9]{};
const char Page[] PROGMEM=R"WEB(<!doctype html>
<html lang="ja"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>VoiceMemory audio test</title>
<style>body{font:16px system-ui,sans-serif;max-width:34rem;margin:2rem auto;padding:0 1rem;background:#f5f6f8;color:#20242a}button{font:inherit;padding:.8rem 1.2rem;margin:.2rem}audio{width:100%;margin:1rem 0}a{display:inline-block;padding:.6rem}#status{overflow-wrap:anywhere}</style>
<h2>VoiceMemory - 音声検証</h2><p>保存済みの録音を選択してください。読み込み後、再生ボタンで確認できます。</p>
<div id="buttons"><button data-slot="1">M1</button><button data-slot="2">M2</button><button data-slot="3">M3</button><button data-slot="4">M4</button></div>
<p id="status" role="status">メモリーを選択</p><audio id="audio" controls preload="none"></audio>
<a id="save" hidden>WAV保存</a><p>検証専用・読み出しのみ。無線機は接続しないでください。通常動作に戻すには本体を再起動します。</p>
<script>
const audio=document.getElementById('audio'),status=document.getElementById('status'),save=document.getElementById('save'),buttons=[...document.querySelectorAll('button[data-slot]')];let url=null;
async function load(n){buttons.forEach(b=>b.disabled=true);audio.pause();audio.removeAttribute('src');audio.load();save.hidden=true;if(url){URL.revokeObjectURL(url);url=null;}status.textContent='M'+n+' 読み込み中...';
try{const r=await fetch('/m'+n+'.wav',{cache:'no-store'});if(!r.ok)throw Error(r.status===404?'録音なし、またはCRC検査失敗':'HTTP '+r.status);const blob=await r.blob();const len=Number(r.headers.get('Content-Length'));if(!len||blob.size!==len||blob.size<46)throw Error('データ長不一致');url=URL.createObjectURL(blob);audio.src=url;save.href=url;save.download='VoiceMemory-M'+n+'.wav';save.hidden=false;status.textContent='M'+n+' 準備完了 / '+((blob.size-44)/16000).toFixed(2)+' 秒';}catch(e){status.textContent='M'+n+' '+e.message;}finally{buttons.forEach(b=>b.disabled=false);}}
buttons.forEach(b=>b.onclick=()=>load(b.dataset.slot));
</script></html>)WEB";
void screen(const char* note){
  Display::Frame f{};snprintf(f.state,sizeof(f.state),"WEB TEST");snprintf(f.note,sizeof(f.note),"%s",note);
  Display::post(f);
}
void wav(uint8_t slot){
  VoiceStorage::Reader reader{};
  if(!VoiceStorage::openRead(reader,slot)){server.send(404,"text/plain","EMPTY OR CRC ERROR");return;}
  const uint32_t length=44+2*reader.count;
  uint8_t header[44];TestWav::header(header,reader.count);
  server.sendHeader("Cache-Control","no-store");
  server.setContentLength(length);server.send(200,"audio/wav","");
  auto client=server.client();
  bool ok=client.write(header,sizeof(header))==sizeof(header);
  uint8_t pcm[512],out[1024];
  const uint32_t start=millis();
  while(ok&&reader.cursor<reader.count&&client.connected()){
    if(uint32_t(millis()-start)>60000){ok=false;break;}
    size_t n=0;
    if(!VoiceStorage::read(reader,pcm,sizeof(pcm),n)||!n){ok=false;break;}
    for(size_t i=0;i<n;++i)TestWav::expand(pcm[i],out+2*i);
    if(client.write(out,n*2)!=n*2){ok=false;break;}
    delay(1);
  }
  if(!ok||reader.cursor!=reader.count)client.stop();
  VoiceStorage::closeRead(reader);
}
}
bool requestedAtBoot(){
  pinMode(Board::REC,INPUT_PULLUP);pinMode(Board::M4,INPUT_PULLUP);
  if(digitalRead(Board::REC)!=LOW||digitalRead(Board::M4)!=LOW)return false;
  delay(40);
  return digitalRead(Board::REC)==LOW&&digitalRead(Board::M4)==LOW;
}
void begin(){
  safetyHoldOff();
  Display::begin();
  screen("WEB TEST START");
  if(!VoiceStorage::begin()){screen("FLASH ERROR");Serial.println("WEB TEST: FLASH ERROR");return;}
  WiFi.persistent(false);
  if(!WiFi.mode(WIFI_AP)){screen("WIFI ERROR");return;}
  snprintf(password,sizeof(password),"%08lu",(unsigned long)(esp_random()%100000000UL));
  const IPAddress ip(192,168,4,1),mask(255,255,255,0);
  if(!WiFi.softAPConfig(ip,ip,mask)||!WiFi.softAP(Ssid,password,1,0,1)){
    WiFi.mode(WIFI_OFF);screen("AP ERROR");return;
  }
  server.on("/",HTTP_GET,[](){server.sendHeader("Cache-Control","no-store");server.send_P(200,"text/html; charset=utf-8",Page);});
  server.on("/m1.wav",HTTP_GET,[](){wav(0);});
  server.on("/m2.wav",HTTP_GET,[](){wav(1);});
  server.on("/m3.wav",HTTP_GET,[](){wav(2);});
  server.on("/m4.wav",HTTP_GET,[](){wav(3);});
  server.onNotFound([](){server.send(404,"text/plain","NOT FOUND");});
  server.begin();running=true;
  char note[32];snprintf(note,sizeof(note),"PW:%s  192.168.4.1",password);screen(note);
  Serial.printf("WEB TEST: SSID=%s PW=%s URL=http://192.168.4.1/\n",Ssid,password);
}
void update(){safetyHoldOff();if(running)server.handleClient();}
}
#endif
