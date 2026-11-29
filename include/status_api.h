#pragma once
#include <ArduinoJson.h>
#include "automation.h"
#include "control_flow.h"

// Serialize cached observations only. No transport, GPIO writes or cloud calls.
inline void makeStatus(JsonDocument& doc,const char* version,bool contactReady,bool closed,
                       bool operational,bool busy,const Observation& observed) {
    doc.clear();
    doc["version"]=version;
    doc["inverted"]=InvertedContact;
    doc["automation_active"]=operational;
    doc["busy"]=busy;
    if(contactReady){
        doc["pump"]=pumpOn(closed);
        doc["contact"]=closed?"closed":"open";
        doc["requested_mode"]=targetForContact(closed)==0?"Estate":"Inverno";
    }else{
        doc["pump"]=nullptr;
        doc["contact"]=nullptr;
        doc["requested_mode"]=nullptr;
    }
    if(observed.mode>=0 && observed.mode<=6){
        doc["plant_mode"]=observed.mode;
        switch(observed.mode){
            case 0:doc["boiler_mode"]="Estate";break;
            case 1:doc["boiler_mode"]="Inverno";break;
            case 5:doc["boiler_mode"]="Spenta";break;
            default:doc["boiler_mode"]="Altra modalita";break;
        }
        if(observed.at>0)doc["last_read_epoch"]=observed.at;
        else doc["last_read_epoch"]=nullptr;
    }else{
        doc["plant_mode"]=nullptr;
        doc["boiler_mode"]=nullptr;
        doc["last_read_epoch"]=nullptr;
    }
}
