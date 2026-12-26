#include "../include/SDIO/iosyscontrol.h"
#include "sdio/sdio.h"
#include "sdio/commands.h"


extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::init()
{
    CSDIO::instance_.ini();
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::finish()
{
    CSDIO::instance_.fini();
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::register_event_handler(std::string uid, IO_EVENT_HANDLER hndl)
{
    CSDIO::instance_.register_event_handler(uid, hndl);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::clear_event_handler(std::string uid)
{
    CSDIO::instance_.clear_event_handler(uid);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::set_productionMode(std::string mode)
{
    if(mode=="ON"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_ON);
    }else if(mode=="OFF"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_OFF);
    }else if(mode=="RNSON"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_RINSING_ON);
    }else if(mode=="RNSOFF"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_RINSING_OFF);
    }else if(mode=="SRUNON"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_SERV_RUN_ON);
    }else if(mode=="SRUNOFF"){
        CSDIO::instance_.tp2_.set_productionMode(control::CONTROL_SERV_RUN_OFF);
    }
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::enable_recirculation(std::string stat)
{
    CSDIO::instance_.tp2_.enable_recirculation(stat);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::enable_temperature_compensation(std::string stat)
{
    CSDIO::instance_.enable_temp_comp(stat);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOSysControl::calibrate_level(std::string calLvl, unsigned int val)
{
    CSDIO::instance_.level_.calibrate_level(calLvl, val);
}


extern "C" SHAIREDLIBSHARED_EXPORT void reset_alarm(std::string alarm)
{
    CSDIO::instance_.reset_alarm(alarm);
}
