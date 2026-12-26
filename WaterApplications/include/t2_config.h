#ifndef T2_CONFIG_H
#define T2_CONFIG_H

//enalble
#define CFG_T2_ENABLE_SYSTEM   "app_settings.t2_enable_system"
#define CFG_T2_RECIRCULATION   "app_settings.t2_enable_recirculation"

//output
#define CFG_T2_OUT_FEEDWATER_PUMP   "app_settings.t2_out_feedwater_pump"
#define CFG_T2_OUT_FEEDWATER_VALVE  "app_settings.t2_out_feedwater_valve"
#define CFG_T2_OUT_RINSING_VALVE    "app_settings.t2_out_rinsing_valve"
#define CFG_T2_OUT_DIVERSION_VALVE  "app_settings.t2_out_diversion_valve"
#define CFG_T2_OUT_PERMIATE_VALVE   "app_settings.t2_out_permiate_valve"
#define CFG_T2_OUT_EDI_VALVE        "app_settings.t2_out_edi_valve"
#define CFG_T2_RECIRCULATION_PUMP   "app_settings.t2_out_recirculation_pump"
#define CFG_T2_RECIRCULATION_VALVE  "app_settings.t2_out_recirculation_valve"

//output variable
#define CFG_T2_OUT_RO_PUMP_VARY     "app_settings.t2_out_ro_pump_vary"
#define CFG_T2_OUT_RO_PUMP_PERCENT  "app_settings.t2_out_ro_pump_percent"
#define CFG_T2_OUT_EDI_CURRENT_VARY     "app_settings.t2_out_edi_current_vary"
#define CFG_T2_OUT_EDI_CURRENT_PERCENT  "app_settings.t2_out_edi_current_percent"

//input
#define CFG_T2_IN_FEEDWATER_PRESSURE_SW   "app_settings.t2_in_feedwater_pressure_sw"

//timing
#define CFG_T2_RINSING_VALVE_ON_TIME    "app_settings.t2_timing_rinsingValveOnTime"
#define CFG_T2_DIVERSION_VALVE_ON_TIME  "app_settings.t2_timing_diverValveOnTime"
#define CFG_T2_DIVERSION_VALVE_OFF_TIME "app_settings.t2_timing_diverValveOffTime"
#define CFG_T2_PRESSURE_BUILD_TIME      "app_settings.t2_timing_pressureBuildTime"
#define CFG_T2_RECIRCULATION_ON_TIME    "app_settings.t2_timing_recirculation_on_time"
#define CFG_T2_RECIRCULATION_OFF_TIME   "app_settings.t2_timing_recirculation_off_time"

// flowmwter
#define CFG_T2_ENABLE_FLOWMETER         "app_settings.t2_enable_flowmeter"

// pressure sensor
#define CFG_T2_ENABLE_PRESSURE_SENSOR   "app_settings.t2_enable_pressure_sensor"
#define CFG_T2_PRESSURE_MIN             "app_settings.t2_pressure_min"
#define CFG_T2_PRESSURE_MAX             "app_settings.t2_pressure_max"
#define CFG_T2_PRESSURE_SAFE_SYSTEM_OFF "app_settings.t2_pressure_safe_to_off"
// cell
#define CFG_SYS_CELL_ENABLE_FEED_WATER   "app_settings.sys.CELL_enbl_feedwater"
#define CFG_SYS_CELL_ENABLE_REV_OSM   "app_settings.sys.CELL_enbl_rev_osm"
#define CFG_SYS_CELL_ENABLE_TYPE_2   "app_settings.sys.CELL_enbl_type_2"
#define CFG_SYS_CELL_ENABLE_TANK   "app_settings.sys.CELL_enbl_tank"



#endif // T2_CONFIG_H
