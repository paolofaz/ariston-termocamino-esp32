#include "status_api.h"
#include <cassert>
#include <cstring>
int main(){
    JsonDocument d;
    makeStatus(d,"1.0.2",false,false,true,false,{});
    assert(d["pump"].isNull() && d["contact"].isNull());
    assert(d["boiler_mode"].isNull() && d["plant_mode"].isNull() && d["last_read_epoch"].isNull());
    assert(d["inverted"].as<bool>()==InvertedContact);
    assert(d["automation_active"].as<bool>());
    makeStatus(d,"1.0.2",true,true,true,true,{1,1795900000});
    assert(d["pump"].is<bool>() && d["pump"].as<bool>()==!InvertedContact);
    assert(!strcmp(d["contact"].as<const char*>(),"closed"));
    assert(!strcmp(d["requested_mode"].as<const char*>(),InvertedContact?"Inverno":"Estate"));
    assert(!strcmp(d["boiler_mode"].as<const char*>(),"Inverno"));
    assert(d["plant_mode"].as<int>()==1 && d["last_read_epoch"].as<int64_t>()==1795900000);
    assert(d["busy"].as<bool>());
    makeStatus(d,"1.0.2",true,false,true,false,{5,1795900000});
    assert(d["pump"].as<bool>()==InvertedContact);
    assert(!strcmp(d["contact"].as<const char*>(),"open"));
    assert(!strcmp(d["boiler_mode"].as<const char*>(),"Spenta"));
    makeStatus(d,"1.0.2",true,false,true,false,{0,1795900000});
    assert(!strcmp(d["boiler_mode"].as<const char*>(),"Estate"));
    makeStatus(d,"1.0.2",true,false,true,false,{2,1795900000});
    assert(!strcmp(d["boiler_mode"].as<const char*>(),"Altra modalita"));
}
