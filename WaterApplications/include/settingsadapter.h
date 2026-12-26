#ifndef SETTINGSADAPTER_H
#define SETTINGSADAPTER_H

#include <string>
#include <vector>
#include <map>
#include "../include/shairedlib_global.h"

namespace settingsAdapter {
extern "C" SHAIREDLIBSHARED_EXPORT void read_vector(std::vector<std::string> &vec, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_vector(std::vector<std::string> &vec, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void read_map(std::map<std::string, std::string> &map, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_map(std::map<std::string, std::string> &map, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void read_string(std::string& str, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_string(std::string str, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void read_uint(unsigned int& val, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_uint(unsigned int val, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void read_bool(bool& val, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_bool(bool val, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void read_bool(bool& val, std::string settings_key);
extern "C" SHAIREDLIBSHARED_EXPORT void write_bool(bool val, std::string settings_key);
}

#endif // SETTINGSADAPTER_H
