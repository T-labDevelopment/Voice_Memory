#include "Controller.h"
#include "Board.h"
#include "AppConfig.h"
#include "AudioCapture.h"
#include "Worker.h"
#include "PttControl.h"
#include "Storage.h"
#include "Display.h"
#include "Settings.h"
#include "Power.h"
#include "PowerGesture.h"
#include "KeyGestures.h"
#include "RecordChord.h"
#include <string.h>
namespace Controller {
namespace {
enum class State { Idle,Select,RecPrep,RecSettle,RecReady,Recording,Saving,PlayPrep,PlaySettle,TxLead,Playing,Release,LoopWait,HoldMic,Fault,SleepWait };
State state=State::Idle;
uint32_t entered=0,txStarted=0,lastFrame=0,lastStore=0,micChanged=0;
uint8_t prev=0,slot=0;KeyGestures::Channels channelKeys;
PowerGesture::Hold sleepHold;
bool recChordLock=false;
bool loopMode=false,txAllowed=AppConfig::TxEnabledAtBoot,recJob=false,stopJob=false,afterLoop=false,failed=false;
bool micRaw=false,micStable=false,bootKeysReleased=false,displayOk=false,storageOk=false,workerOk=false,monitorOk=false;
uint32_t samples=0,limit=0,stored[4]{};
bool valid[4]{};
char note[32]="READY";
const char* name(State s){
  switch(s){case State::Idle:return "IDLE";case State::Select:return "REC SELECT";case State::RecPrep:return "REC PREP";
  case State::RecSettle:return "REC PREP";case State::RecReady:return "REC READY";case State::Recording:return "REC";
  case State::Saving:return "SAVING";case State::PlayPrep:return "PLAY PREP";case State::PlaySettle:return "PLAY PREP";
  case State::TxLead:return "TX LEAD";case State::Playing:return "PLAY";case State::Release:return "STOPPING";
  case State::LoopWait:return "LOOP WAIT";case State::HoldMic:return "RELEASE MIC";case State::Fault:return "ERROR";case State::SleepWait:return "SLEEP";}
  return "?";
}
void message(const char* s){snprintf(note,sizeof(note),"%s",s);}
void enter(State s){state=s;entered=millis();}
bool elapsed(uint32_t ms){return uint32_t(millis()-entered)>=ms;}
bool playState(){return state==State::PlayPrep||state==State::PlaySettle||state==State::TxLead||state==State::Playing;}
void release(bool repeat,bool error){
  PttControl::requestTx(false,false);afterLoop=repeat;failed=error;enter(State::Release);
}
void cancelWork(const char* why){
  loopMode=false;message(why);stopJob=true;Worker::cancel();PttControl::requestTx(false,false);
  // A recording with PTT held must not reconnect the rig until PTT is released.
  if(recJob&&PttControl::relayOn()&&micRaw)enter(State::HoldMic);else release(false,false);
}
void startPlay(uint8_t s,bool repeat){
  if(!storageOk||!workerOk||!displayOk||micRaw||Worker::busy()){message("NOT READY");return;}
  slot=s;Settings::setSlot(s);samples=0;limit=stored[s];loopMode=repeat;recJob=false;stopJob=false;failed=false;afterLoop=false;
  if(!valid[s]){message("EMPTY");loopMode=false;return;}
  if(!Worker::launch(Worker::Kind::Play,s,0)){message("WORKER ERROR");enter(State::Fault);return;}
  message("CHECK CRC");enter(State::PlayPrep);
}
void startRec(uint8_t s){
  if(!storageOk||!workerOk||!displayOk||micRaw||Worker::busy()){message("RELEASE MIC / WAIT");return;}
  slot=s;Settings::setSlot(s);samples=0;loopMode=false;recJob=true;stopJob=false;failed=false;afterLoop=false;
  uint32_t sec=AudioCapture::flashSafe()?Board::RECORD_LIMIT_S:8;
  limit=sec*Board::SAMPLE_RATE;
  if(!Worker::launch(Worker::Kind::Record,s,sec)){message("WORKER ERROR");enter(State::Fault);return;}
  message(sec==120?"ERASE INACTIVE BANK":"RAM LIMIT 8s");enter(State::RecPrep);
}
void show(){
  Display::Frame f{};snprintf(f.state,sizeof(f.state),"%s",name(state));snprintf(f.note,sizeof(f.note),"%s",note);
  f.slot=slot;f.samples=state==State::Idle?stored[slot]:samples;f.limit=state==State::Idle?VoiceStorage::MaxSamples:limit;
  f.loop=loopMode;f.tx=PttControl::txOn();f.relay=PttControl::relayOn();f.mic=micRaw;f.txAllowed=txAllowed;
  f.usb=Power::usb()==Power::Usb::Present;f.usbKnown=Power::usb()!=Power::Usb::Unknown;Display::post(f);
}
// Nonblocking diagnostic output: no ADC reads while the worker owns ADC1.
void traceState(){
  static char last[128]{};
  char line[128];
  const auto w=Worker::status();
  snprintf(line,sizeof(line),"D M%u %s W%u P%u R%u N%lu %s",
    unsigned(slot+1),name(state),unsigned(w.stage),unsigned(micRaw),
    unsigned(PttControl::relayOn()),(unsigned long)(samples/8000),note);
  if(strcmp(line,last)==0)return;
  const size_t len=strlen(line);
  if(Serial.availableForWrite()<int(len+2))return;
  Serial.println(line);
  memcpy(last,line,len+1);
}
void done(const Worker::Status& w){
  samples=w.samples;
  if(recJob&&w.ok){valid[slot]=true;stored[slot]=w.samples;message("SAVED");}
  else if(!stopJob)message(w.ok?"PLAY COMPLETE":w.message);
  const bool err=!w.ok&&!w.stopped&&!stopJob;
  const bool repeat=!recJob&&loopMode&&w.ok&&!stopJob&&!micRaw;
  Worker::acknowledge();
  if(recJob&&PttControl::relayOn()&&micRaw){failed=err;afterLoop=false;enter(State::HoldMic);}
  else if(state==State::Release||state==State::HoldMic){failed|=err;afterLoop=false;}
  else release(repeat,err);
}
}
bool begin(){
  monitorOk=PttControl::begin();inputsBegin();Settings::begin();Power::begin();slot=Settings::slot();
  storageOk=VoiceStorage::begin();workerOk=Worker::begin();displayOk=Display::begin();
  if(storageOk)for(uint8_t i=0;i<4;i++){VoiceStorage::Info v{};if(!VoiceStorage::info(i,v)){storageOk=false;break;}valid[i]=v.valid;stored[i]=v.samples;}
  if(!storageOk||!workerOk||!displayOk||!monitorOk){message("INIT ERROR");enter(State::Fault);}else message("READY - TX INHIBIT");
  show();return storageOk&&workerOk&&displayOk&&monitorOk;
}
bool idle(){return state==State::Idle&&!Worker::busy();}
bool txEnable(bool on){
  if(!on){txAllowed=false;if(playState()||state==State::LoopWait)cancelWork("TX DISABLED");return true;}
  if(!Display::ready()||!idle()||digitalRead(Board::MIC_PTT)==HIGH||!storageOk||!workerOk||!displayOk||!monitorOk)return false;
  txAllowed=true;message("TX TEST ENABLED");return true;
}
void stop(){if(!idle()&&state!=State::Fault&&state!=State::Saving)cancelWork("STOPPED");}
void status(){
  Serial.printf("%s M%u samples=%lu gap=%lu TX=%u RELAY=%u MIC=%u USBmv=%lu IRAM=%u note=%s\n",name(state),unsigned(slot+1),(unsigned long)samples,(unsigned long)Settings::gap(),unsigned(PttControl::txOn()),unsigned(PttControl::relayOn()),unsigned(micRaw),(unsigned long)Power::millivolts(),unsigned(AudioCapture::flashSafe()),note);
}
void update(){
  PttControl::heartbeat();inputsUpdate();const auto in=inputsSnapshot();const auto now=millis();const bool raw=in.micPtt;
  if(raw!=micRaw){micRaw=raw;micChanged=now;}
  if(micRaw||uint32_t(now-micChanged)>=AppConfig::MicReleaseDebounceMs)micStable=micRaw;
  // During startup the manual NC path remains available; automatic functions wait
  // for the first normal display frame and a fresh button press.
  if(!Display::ready()){
    PttControl::off();prev=in.buttons;channelKeys.reset(in.buttons>>1);bootKeysReleased=false;
    if(uint32_t(now-lastFrame)>=200){lastFrame=now;show();}
    return;
  }
  // Raw manual PTT always removes auto PTT first, independent of worker progress.
  if(PttControl::takeTrip()&&playState())cancelWork(micRaw?"MIC PRIORITY":"PTT GUARD TRIP");
  if(playState()&&micRaw)cancelWork("MIC PRIORITY");
  if(PttControl::txOn()&&uint32_t(now-txStarted)>=AppConfig::TxMaxMs)cancelWork("TX TIMEOUT");
  uint8_t rise=in.buttons&~prev;prev=in.buttons;
  if(!bootKeysReleased){channelKeys.reset(in.buttons>>1);if(!in.buttons)bootKeysReleased=true;rise=0;}
  if(sleepHold.update(now,in.buttons==32U,idle()&&bootKeysReleased,
                      (rise&32U)!=0,AppConfig::PowerHoldMs)){
    Power::update();
    if(micRaw||micStable)message("SLEEP BLOCKED: MIC PTT");
    else if(!Power::usbSleepAllowed())message(Power::usb()==Power::Usb::Present?"SLEEP BLOCKED: USB":"SLEEP BLOCKED: USB ?");
    else{message("RELEASE SLEEP KEY");enter(State::SleepWait);}
  }else if((rise&32U)&&state==State::Select){
    message("SELECT CANCELLED");enter(State::Idle);recChordLock=true;
  }else if((rise&32U)&&!idle()&&state!=State::Saving&&state!=State::Fault&&state!=State::SleepWait){
    cancelWork("STOPPED");
  }
  // REC is a held modifier, never a latched selection. Consume the entire
  // chord through release so a recording selection cannot become playback.
  if(recChordLock){
    channelKeys.reset(in.buttons>>1);
    if(!(in.buttons&31U))recChordLock=false;
  }else if(bootKeysReleased&&(idle()||state==State::Select)&&(in.buttons&1U||state==State::Select)){
    channelKeys.reset(in.buttons>>1);
    const auto ev=RecordChord::evaluate(in.buttons,rise,state==State::Select);
    if(micRaw||micStable){
      message("RELEASE MIC / RETRY");enter(State::Idle);recChordLock=true;
    }else if(ev.action==RecordChord::Action::Record){
      recChordLock=true;enter(State::Idle);startRec(ev.slot);
    }else if(ev.action==RecordChord::Action::Cancel){
      message("SELECT CANCELLED");enter(State::Idle);recChordLock=(in.buttons&31U)!=0;
    }else if(ev.action==RecordChord::Action::Select&&state!=State::Select){
      message("HOLD REC + M1-M4");enter(State::Select);
    }
  }else{
    if(rise&1U){
      if(state==State::Fault&&!Worker::busy()&&!micRaw&&storageOk&&workerOk&&displayOk&&monitorOk){
        message("READY");enter(State::Idle);
      }else if(!idle()&&state!=State::Saving&&state!=State::SleepWait)cancelWork("CANCELLED");
    }
    const auto mode=idle()?KeyGestures::Mode::Idle:
      (state==State::Fault||state==State::SleepWait||state==State::Saving||state==State::Select)?
        KeyGestures::Mode::Ignore:KeyGestures::Mode::Active;
    if(bootKeysReleased){
      const auto ev=channelKeys.update(in.buttons>>1,mode,now,AppConfig::LongPressMs);
      if(ev.action==KeyGestures::Action::Play)startPlay(ev.slot,ev.loop);
      else if(ev.action==KeyGestures::Action::Stop)cancelWork("STOPPED");
    }
  }
  const auto w=Worker::status();
  if(w.stage==Worker::Stage::Done)done(w);else if(Worker::busy())samples=w.samples;
  switch(state){
    case State::Idle:
      PttControl::off();Power::update();
      if(!micRaw&&uint32_t(now-lastStore)>=1000){lastStore=now;if(!Settings::flush())message("SETTINGS ERROR");}
      break;
    case State::Select:if(elapsed(AppConfig::ArmTimeoutMs)){message("SELECT TIMEOUT");enter(State::Idle);recChordLock=true;}break;
    case State::RecPrep:
      if(elapsed(AppConfig::PrepTimeoutMs))cancelWork("PREP TIMEOUT");
      else if(w.stage==Worker::Stage::Ready){
        if(micRaw||micStable)message("RELEASE MIC / WAIT");
        else{PttControl::relay(true);message("RELAY SETTLE");enter(State::RecSettle);}
      }
      break;
    case State::RecSettle:
      if(elapsed(AppConfig::RelaySettleMs)){if(micRaw)cancelWork("RELEASE MIC");else{message("PRESS MIC PTT");enter(State::RecReady);}}
      break;
    case State::RecReady:
      if(elapsed(AppConfig::ArmTimeoutMs))cancelWork("ARM TIMEOUT");
      else if(micRaw){Worker::start();message("RECORDING");enter(State::Recording);}
      break;
    case State::Recording:
      if(!micStable)Worker::endRecord();
      if(w.stage==Worker::Stage::Saving){message("VERIFY FLASH");enter(State::Saving);}
      else if(elapsed(limit/8+2000))cancelWork("REC TIMEOUT");
      break;
    case State::Saving:break; // never re-enable outputs or start another writer during commit
    case State::PlayPrep:
      if(elapsed(AppConfig::PrepTimeoutMs))cancelWork("PREP TIMEOUT");
      else if(w.stage==Worker::Stage::Ready&&!micRaw){PttControl::relay(true);enter(State::PlaySettle);}
      break;
    case State::PlaySettle:
      if(elapsed(AppConfig::RelaySettleMs)){
        if(txAllowed&&!PttControl::requestTx(true,true)){cancelWork("PTT BLOCKED");break;}
        txStarted=now;enter(State::TxLead);
      }break;
    case State::TxLead:if(elapsed(AppConfig::TxLeadMs)){Worker::start();message(txAllowed?"PLAY / AUTO PTT":"PLAY / TX INHIBIT");enter(State::Playing);}break;
    case State::Playing:if(elapsed(AppConfig::TxMaxMs))cancelWork("PLAY TIMEOUT");break;
    case State::Release:
      if(recJob&&PttControl::relayOn()&&micRaw){enter(State::HoldMic);break;}
      if(elapsed(AppConfig::RelayReleaseMs))PttControl::relay(false);
      if(!PttControl::relayOn()&&!Worker::busy()){
        if(failed){loopMode=false;enter(State::Fault);}
        else if(afterLoop&&loopMode&&!micRaw){message("PTT OFF / LOOP WAIT");enter(State::LoopWait);}
        else{loopMode=false;enter(State::Idle);}
      }break;
    case State::LoopWait:
      if(micRaw)cancelWork("MIC PRIORITY");
      else if(elapsed(Settings::gap())){if(valid[slot])startPlay(slot,true);else{loopMode=false;message("EMPTY");enter(State::Idle);}}
      break;
    case State::HoldMic:
      if(!micStable&&!Worker::busy())release(false,failed);
      break;
    case State::Fault:PttControl::off();break;
    case State::SleepWait:
      Power::update();
      if(micRaw||micStable||!Power::usbSleepAllowed()||
         Worker::busy()||PttControl::txOn()||PttControl::relayOn()){
        message("SLEEP BLOCKED");enter(State::Idle);
      }else if(in.buttons&31U){message("SLEEP CANCELLED");enter(State::Idle);}
      else if(!in.buttons&&elapsed(150)){
        if(!Settings::flush()){message("SETTINGS ERROR");enter(State::Idle);}
        else if(!Power::sleep()){message("SLEEP ERROR");enter(State::Idle);}
      }
      break;
  }
  traceState();
  if(uint32_t(now-lastFrame)>=200){lastFrame=now;show();}
}
}
