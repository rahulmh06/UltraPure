#include "sysinfo.h"

#include "sdio/sdio.h"
#include "sdio/commands.h"

#include <QDebug>
void sysinfo::getHardwareVersion()
{
    // system_info_.clear();
    CSDIO::instance_.io_device_ << HW_VER;
    // std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // qDebug() << "getHardwareVersion: " << system_info_.c_str();
    // return system_info_;
}

void sysinfo::getSoftwareVersion()
{
    // system_info_.clear();
    CSDIO::instance_.io_device_ << SW_VER;
    // std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // qDebug() << "getSoftwareVersion: " << system_info_.c_str();
    // return system_info_;
}

void sysinfo::getModelNumber()
{
    // system_info_.clear();
    CSDIO::instance_.io_device_ << MODEL_NO;
    // std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // qDebug() << "getModelNumber: " << system_info_.c_str();
    // return system_info_;
}

void sysinfo::getSerialNumber()
{
    // system_info_.clear();
    CSDIO::instance_.io_device_ << SERIAL_NO;
    // std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // qDebug() << "getSerialNumber: " << system_info_.c_str();
    // return system_info_;
}



void sysinfo::setModelNumber(std::string modelno)
{

}

void sysinfo::setSerialNumber(std::string serno)
{

}
