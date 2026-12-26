#include "leakdetector.h"

#include "sdio/commands.h"
#include "sdio/sdio.h"

#include "../include/settingsadapter.h"
#include "../include/configuration.h"

void leakdetector::load_leak_detector()
{
    try{
        bool val;
        settingsAdapter::read_bool(val, CFG_SYS_LEAKDETECTOR_1);
        if(val){
            CSDIO::instance_.enable_leak_detection(LEAKDETECTOR_Id::LEAK_DETECTOR_1, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_leak_detection(LEAKDETECTOR_Id::LEAK_DETECTOR_1, control::CONTROL_OFF);
        }

        settingsAdapter::read_bool(val, CFG_SYS_LEAKDETECTOR_2);
        if(val){
            CSDIO::instance_.enable_leak_detection(LEAKDETECTOR_Id::LEAK_DETECTOR_2, control::CONTROL_ON);
        }else{
            CSDIO::instance_.enable_leak_detection(LEAKDETECTOR_Id::LEAK_DETECTOR_2, control::CONTROL_OFF);
        }
     }catch(...){}
}
