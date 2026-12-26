#include "../include/SDIO/iocom.h"
#include "sdio/sdio.h"
#include "sdio/commands.h"


extern "C" SHAIREDLIBSHARED_EXPORT void IOCom::get_sys_info(std::string query)
{
    CSDIO::instance_.get_sys_info(query);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOCom::set_sys_info(std::string infoType, std::string info)
{
    CSDIO::instance_.set_sys_info(infoType, info);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOCom::get_port_list(std::string &infoType)
{
    CSDIO::instance_.get_port_list(infoType);
}

extern "C" SHAIREDLIBSHARED_EXPORT void IOCom::enable_digital_output(int ioID)
{
    CSDIO::instance_.enable_digital_output(ioID, control::CONTROL_ON);
}
