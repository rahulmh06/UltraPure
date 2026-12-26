#ifndef IOSYSCONTROL_H
#define IOSYSCONTROL_H

#include "../include/shairedlib_global.h"
#include <string>
#include <functional>

namespace IOSysControl
{
enum IO_EVENT{
    EVENT_CONNECTED,
    EVENT_DISCONNECTED,
    EVENT_VERSION_INFO,
    TYPE2_STATE_STATUS,
    LEAK_ALARM,
    UV_FB_ALARM,
    PRESSURE_LOW_ALARM,
    TEMPERATURE_RESISTIVITY,
    MEASURED_LEVEL,
    EVENT_LINK_LOST,        // no heartbeat from the card for 3 s
    EVENT_LINK_RESTORED
};
typedef std::function<void (IO_EVENT, std::string)> IO_EVENT_HANDLER;

extern "C" SHAIREDLIBSHARED_EXPORT void init();
extern "C" SHAIREDLIBSHARED_EXPORT void finish();
extern "C" SHAIREDLIBSHARED_EXPORT void register_event_handler(std::string uid, IO_EVENT_HANDLER hndl);
extern "C" SHAIREDLIBSHARED_EXPORT void clear_event_handler(std::string uid);

extern "C" SHAIREDLIBSHARED_EXPORT void set_productionMode(std::string mode);
extern "C" SHAIREDLIBSHARED_EXPORT void enable_temperature_compensation(std::string stat);

extern "C" SHAIREDLIBSHARED_EXPORT void enable_recirculation(std::string stat);


//calLvl ->
// "min" %
// "max" %
// "start" %
// "liters"
// "empty" count
// "full" count
extern "C" SHAIREDLIBSHARED_EXPORT void calibrate_level(std::string calLvl, unsigned int val);

extern "C" SHAIREDLIBSHARED_EXPORT void reset_alarm(std::string alarm);


// {
// CSDIO::instance_.enable_uvfb_detection(fbID,CSDIO::control::CONTROL_ON);
// }

}

#endif // IOSYSCONTROL_H
