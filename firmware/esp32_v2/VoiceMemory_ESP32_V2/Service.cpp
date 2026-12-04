#include "Board.h"
#include "Service.h"
#include "Controller.h"
#include "Settings.h"
#include <string.h>
#include <stdlib.h>
namespace {
char line[48];size_t used=0;bool overflow=false;
void cmd(){
  if(!strcmp(line,"status"))Controller::status();
  else if(!strcmp(line,"stop"))Controller::stop();
  else if(!strcmp(line,"tx test on"))Serial.println(Controller::txEnable(true)?"TX TEST ENABLED FOR THIS BOOT ONLY":"REJECTED");
  else if(!strcmp(line,"tx off")){Controller::txEnable(false);Serial.println("TX INHIBIT");}
  else if(!strncmp(line,"gap ",4)){
    char* end=nullptr;unsigned long ms=strtoul(line+4,&end,10);
    Serial.println(end!=line+4&&!*end&&Controller::idle()&&Settings::setGap(ms)&&Settings::flush()?"GAP SAVED":"REJECTED");
  }else if(!strcmp(line,"help"))Serial.println("status | stop | tx test on | tx off | gap 1000..60000");
  else Serial.println("UNKNOWN COMMAND");
}
}
void serviceBegin(){Serial.println("Pilot: radio disconnected / dummy load. TX inhibit at boot. Type help.");}
void serviceUpdate(){
  // Limit input work per tick to avoid starving PTT supervision.
  for(unsigned n=0;n<16&&Serial.available();++n){
    int c=Serial.read();if(c=='\r')continue;
    if(c=='\n'){if(!overflow&&used){line[used]=0;cmd();}used=0;overflow=false;}
    else if(!overflow&&used<sizeof(line)-1)line[used++]=char(c);else overflow=true;
  }
}
