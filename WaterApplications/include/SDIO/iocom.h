#ifndef IOCOM_H
#define IOCOM_H

#include "../include/shairedlib_global.h"
#include <string>

namespace IOCom
{

//query ->
// "HVER" -> hardware version
// "SVER" -> software version
// "MDLN" -> model no
// "SRNO" -> serial no
extern "C" SHAIREDLIBSHARED_EXPORT void get_sys_info(std::string query);
// "MDLN" -> model no
// "SRNO" -> serial no
extern "C" SHAIREDLIBSHARED_EXPORT void set_sys_info(std::string infoType, std::string info);

extern "C" SHAIREDLIBSHARED_EXPORT void get_port_list(std::string &infoType);

extern "C" SHAIREDLIBSHARED_EXPORT void enable_digital_output(int ioID);

}

#endif // IOCOM_H
