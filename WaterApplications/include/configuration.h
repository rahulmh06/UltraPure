#ifndef CONFIGURATION
#define CONFIGURATION

#include <QtCore/QtGlobal>
#include <string>

#if defined(Q_OS_LINUX)
#define CFG_FILE  "/etc/setpws.cfg"
const std::string CFG_LOG_PATH("/var/wappLog/");
#elif defined(Q_OS_WIN)
#define CFG_FILE  "C:/Windows/AppData/etc/setpws.cfg"
const std::string CFG_LOG_PATH("C:/Windows/AppData/var/Log_Files/");
#endif

#define CFG_STORAGE_NAME    "setpws"

#define MAX_PRESSURE_SENCE 1
#define MAX_FLOW 2
#define MAX_AO 4
#define MAX_DO 18
#define MAX_DI 5
#define MAX_UVFB 3

#define MAX_CELL 12

// system configuration
#define CFG_SYS_NAME             "app_settings.sys.name"

//input
#define CFG_SYS_LEAKDETECTOR_1   "app_settings.sys.LEAKDETECTOR_1"
#define CFG_SYS_LEAKDETECTOR_2   "app_settings.sys.LEAKDETECTOR_2"

//optput
#define CFG_SYS_OUTPUT_EN_DIS   "app_settings.sys.output_enable_disable"
#define CFG_SYS_VARY_OUTPUT_EN_DIS   "app_settings.sys.vary_output_enable_disable"

// temperature compensation
#define CFG_SYS_TEMP_COMP        "app_settings.sys.temp_comp"

// cell constant
#define CFG_SYS_CELL_CONSTANT   "app_settings.sys.cell_constant"

//underflow pulses
#define CFG_SYS_UNDERFLOW_PULSE_MAP   "app_settings.sys.underflow_pulse_map"
//overflow pulses
#define CFG_SYS_OVERFLOW_PULSE_MAP   "app_settings.sys.overflow_pulse_map"

//system name
#define CFG_SYS_SYSTEM_NAME     "app_settings.sys.name"
#define CFG_SYS_SYSTEM_NAME_MAP "app_settings.sys.name.map"

// system configuration
#define FEEDWATERSENCE_EN   0
#define FEEDWATERCOND_EN    1
#define ROWATERCOND_EN      2
#define TYPEIICOND_EN       3
#define TANKLEVEL_EN        4
#define TYPEICOND_EN        5
#define EDIPRESENT_EN       6
#define UVPRESENT_EN        7
#define VOLUMEDISPENCE_EN   8
#define PRESSURESENSE_EN    9
#define FLOWMETER_EN        10
#define EXTERNAL24V_EN      11
#define TOTALFLOWGEN_EN     12
#define TOTALVOLUME_EN      13
#define ALARMSHOW_EN        14
#define TOC_EN              15
#define TANKCOND_EN         16

#endif // CONFIGURATION
