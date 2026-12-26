#ifndef SYSINFO_H
#define SYSINFO_H

#include <string>

class sysinfo
{
public:
    void getHardwareVersion();
    void getSoftwareVersion();
    void getModelNumber();
    void getSerialNumber();

    void setModelNumber(std::string modelno);
    void setSerialNumber(std::string serno);
};

#endif // SYSINFO_H
