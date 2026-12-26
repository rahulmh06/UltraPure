#include <vector>
#include <map>
#include <string>
#include "ss/setting.h"
#include "ss/configuration.h"
#include "ss/file_storage.h"
#include "../include/configuration.h"
#include "../include/settingsadapter.h"
#include "encode_decode/encrypt.h"

std::string key = "THISISMYKEY";
//std::string key = "MYKEYCHANGE";

// this ket should be used as application lock key.
// 1. the settings will be generated with  x key
// 2. same key will be installed at application - application registration
// 3. there might be different settings with different key and will applicable only the defined key.
// 3. using this key only the application will run.
// 4. in case of any malfunction the key will reset.

void ss::init_settings( )
{
    def_cfg().add_storage(TTEXT(CFG_STORAGE_NAME), new file_storage(TTEXT(CFG_FILE)));
    def_cfg().set_error_handler(err::do_log_do_dbg_wnd);
}

extern "C"  SHAIREDLIBSHARED_EXPORT void read_vector(std::vector<std::string> &vec, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    vec = ss::array(ss::setting(TTEXT(settings_key))).operator std::vector<std::string>();
}

extern "C"  SHAIREDLIBSHARED_EXPORT void write_vector(std::vector<std::string> &vec, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    ss::array(ss::setting(TTEXT(settings_key))) = vec;
}

extern "C"  SHAIREDLIBSHARED_EXPORT void read_map(std::map<std::string, std::string> &map, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    map = ss::coll(ss::setting(TTEXT(settings_key))).operator std::map<std::string, std::string>();
}

extern "C"  SHAIREDLIBSHARED_EXPORT void write_map(std::map<std::string, std::string> &map, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    ss::coll(ss::setting(TTEXT(settings_key))) = map;
}

extern "C"  SHAIREDLIBSHARED_EXPORT void read_string(std::string& str, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    str = ss::setting<std::string>(TTEXT(settings_key));
}

extern "C"  SHAIREDLIBSHARED_EXPORT void write_string(std::string str, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    ss::setting<std::string>(TTEXT(settings_key)) = str;
}

extern "C"  SHAIREDLIBSHARED_EXPORT void read_uint(unsigned int& val, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    val = ss::setting<unsigned int>(TTEXT(settings_key));
}

extern "C"  SHAIREDLIBSHARED_EXPORT void write_uint(unsigned int val, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    ss::setting<unsigned int>(TTEXT(settings_key)) = val;
}

extern "C"  SHAIREDLIBSHARED_EXPORT void read_bool(bool& val, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    val = ss::setting<bool>(TTEXT(settings_key));
}

extern "C"  SHAIREDLIBSHARED_EXPORT void write_bool(bool val, std::string settings_key)
{
    settings_key = CFG_STORAGE_NAME + std::string(".") +encrypt(settings_key, key);
    ss::setting<bool>(TTEXT(settings_key)) = val;
}
