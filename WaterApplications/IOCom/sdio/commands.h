#ifndef COMMANDS_H
#define COMMANDS_H

enum class control{
    CONTROL_UNDEFINED,
    CONTROL_OFF,
    CONTROL_ON,
    CONTROL_RINSING_ON,
    CONTROL_RINSING_OFF,
    CONTROL_SERV_RUN_ON,
    CONTROL_SERV_RUN_OFF,
    CONTROL_DISINFECTION
};

enum class type2_OutId{
    FEEDWATER_PRESSURE_PUMP,
    FEEDWATER_VALVE,
    RINSING_VALVE,
    DIVERSION_VALVE,
    PERMIAT_VALVE,
    EDI,
    RECIRCULATION_PUMP,
    RECIRCULATION_VALVE
};

enum class LEAKDETECTOR_Id{
    UNKNOWN_LEAK_DETECTOR,
    LEAK_DETECTOR_1,
    LEAK_DETECTOR_2
};

enum class type2_VariableOutId{
    RO_PUMP,
    EDI_CURRENT,
};

enum class type2_InputId{
    PRESSURE_SENSOR,
    FLOW_METER_INPUT,
    PRESSURE_METER_INPUT
};

enum class type2_timing{
    RINSING_VALVE_ON_TIME,
    DIVERSION_VALVE_ON_TIME,
    DIVERSION_VALVE_OFF_TIME,
    PRESSURE_BUILD_TIME,
    RECIRCULATION_ON_TIME,
    RECIRCULATION_OFF_TIME,
    PRESSURE_MINIMUM,
    PRESSURE_MAXIMUM,
    PRESSURE_SAFE_TO_OFF
};

//leak alrm dis/enbl
#define LEAK_ON                                 "<EL"
#define LEAK_OFF                                "<DL"
#define LEAK_SET                                "<AL"
#define LEAK_RESET                              "<RL"

//digital output
#define DO_ENABLE                               "<ED"
#define DO_DISABLE                              "<DD"
#define DO_ON                                   "<OD"
#define DO_OFF                                  "<FD"
#define AO_ENABLE                               "<EA"
#define AO_DISABLE                              "<DA"


//uvfb alrm dis/enbl
#define UVFB_ENABLE                             "<EU"
#define UVFB_DISABLE                            "<DU"
#define UVFB_SET                                "<AU"
#define UVFB_RESET                              "<RU"

//flowmeter
#define FLOWMETER_ENABLE                        "<EF"
#define FLOWMETER_DISABLE                       "<DF"

//pressure sensor
#define PRESSURE_SENSOR_INPUT_ENABLE            "<EP"
#define PRESSURE_SENSOR_INPUT_DISABLE           "<DP"

//cell/temp comp dis/enbl
#define CELL_ENABLE                             "<EC"
#define CELL_DISABLE                            "<DC"
#define CELL_TEMP_COMP_ENABLE                   "<ET"
#define CELL_TEMP_COMP_DISABLE                  "<DT"
#define CELL_DISPLAY_ENABLE                     "<ER"
#define CELL_DISPLAY_DISABLE                    "<DR"


#define CELL_CAL_CONST                          "<CG"

#define CELL_REFERANCE_RESISTOR                 "<Ca"
#define TEMPERATURE_REFERANCE_RESISTOR          "<Cb"

//flowmeter pulse
#define UNDER_FLOW_PULSES                       "<CH"
#define OVER_FLOW_PULSES                        "<CI"

// level measurement
#define LEVEL_ENABLE                             "<EV"
#define LEVEL_DISABLE                            "<DV"
#define LEVEL_CAL_FULL                           "<CA"
#define LEVEL_CAL_EMPTY                          "<CB"
#define LEVEL_CAL_START                          "<CC"
#define LEVEL_CAL_MIN                            "<CD"
#define LEVEL_CAL_MAX                            "<CE"
#define LEVEL_CAL_LITERS                         "<CF"

// system info
#define HW_VER                                  "<VHXX>"
#define SW_VER                                  "<VSXX>"
#define MODEL_NO                                "<VMXX>"
#define SERIAL_NO                               "<VNXX>"


// type 2 ---------------------------------------------------------
#define ENABLE_T2_PRODUCTION                    "<2@01>"
#define DISABLE_T2_PRODUCTION                   "<2@00>"

#define ENABLE_T2_RECIRCULATION                 "<2#01>"
#define DISABLE_T2_RECIRCULATION                "<2#00>"

//type 2production
#define PRODUCTION_STANDBY                      "<20xx>"
#define START_PRODUCTION                        "<21xx>"
#define STOP_RINSING                            "<22xx>"
#define START_RINSING                           "<23xx>"
#define STOP_SERV_RUN                           "<24xx>"
#define START_SERVE_RUN                         "<25xx>"

// #define START_DISINFECTION                      "<23xx>"

// t2 output id
#define FEEDWATER_PRESSURE_PUMP_ID              "<2A"
#define FEEDWATER_VALVE_ID                      "<2B"
#define RINSING_VALVE_ID                        "<2D"
#define DIVERSION_VALVE_ID                      "<2E"
#define PERMIAT_VALVE_ID                        "<2F"
#define EDI_ID                                  "<2G"
#define RECIRCULATION_PUMP_ID                   "<2H"
#define RECIRCULATION_VALVE_ID                  "<2I"

#define RO_PUMP_ID                              "<2N"
#define RO_PUMP_FULL_SPEED                      1000    // 100.0 %
#define EDI_CURRENT_ID                          "<2O"


// input id
#define FEEDWATER_PRESSURE_SENSOR_ID            "<2!"
#define FEEDWATER_FLOWMETER_ID                  "<2$"
#define PRESSURE_SENSOR_INPUT_ID                "<2%"

// timings
#define RINSING_VALVE_ON_TIME_ID                "<2a"
#define DIVERSION_VALVE_ON_TIME_ID              "<2b"
#define DIVERSION_VALVE_OFF_TIME_ID             "<2c"
#define PRESSURE_BUILD_TIME_ID                  "<2d"
#define RECIRCULATION_ON_TIME_ID                "<2e"
#define RECIRCULATION_OFF_TIME_ID               "<2f"
#define PRESSUER_MINIMUM_BAR_ID                 "<2g"
#define PRESSUER_MAXIMUM_BAR_ID                 "<2h"
#define PRESSUER_SAFE_OFF_BAR_ID                "<2i"

// type 2 state status
#define TYPE_2_STATE_STATUS                     "<2{"



// type 1 -------------------------------------------------------------
#define ENABLE_T1_PRODUCTION                    "<1@11>"
#define DISABLE_T1_PRODUCTION                   "<1@10>"

#define ENABLE_T1_RECURSION                     "<1@21>"
#define DISABLE_T1_RECURSION                    "<1@20>"

#define ENABLE_T1_TOC                           "<1@31>"
#define DISABLE_T1_TOC                          "<1@30>"


//type 1 dispencing
#define DISPENCING_STANDBY                      "<10xx>"
#define START_DISPENCING                        "<11xx>"

// t1 output id
#define TANK_PUMP_ID                            "<1A"
#define T1_FEEDWATER_VALVE_ID                   "<1B"
#define ULTRA_PURE_PUMP_ID                      "<1C"
#define UV_LIGHT_ID                             "<1D"
#define T1_RINSING_VALVE_ID                     "<1E"
#define PRODUCT_VALVE_ID                        "<1F"

// timings
#define DIPECING_COUNT_ID                       "<1a"
#define RECURSION_RUN_TIME_ID                   "<1b"
#define RECURSION_PAUSE_TIME_ID                 "<1c"
#define T1_RINSING_TIME_ID                      "<1d"


//#define UVFB_SET                                "<AU"
//#define UVFB_RESET                              "<RU"


// ack
// card -> pc: send the configuration again
#define CONFIG_REQUEST                          "<CR01>"

#define ACK                                     "*0\x06"

//// SDIO constants------------
//#define MAX_APPS                                10
//#define MAX_ALARMS                              16
//#define CARD_INIT_DELAY                         100
//#define QUERY_REPONSE_DELAY                     50   // changed from 20 to 50ms Santosh
//#define FAILED_OP_RETRY_COUNT                   3
//#define UV_SENSORS_COUNT                        2
//#define LOAD_CELL_SENSORS_COUNT                 2

//#define UV_SENSOR_1                             1
//#define UV_SENSOR_2                             2

//#define LOAD_CELL_SENSOR_1                      1
//#define LOAD_CELL_SENSOR_2                      2

//#define NO_OF_MOTORS                            6
//#define DRIVE1                                  0
//#define DRIVE2                                  1
//#define DRIVE3                                  2
//#define DRIVE4                                  3
//#define DRIVE5                                  4
//#define DRIVE6                                  5

//#define LOAD_CELL_SELECT                        "Select Load Cell"
//#define LOAD_CELL_HBM                           "HBM Load Cell"
//#define LOAD_CELL_WIPOTEC                       "Wipotec Load Cell"

////#define NO_OF_TRACK_SELECT                      "Select no of track"
//#define TRACK_12                                "12"
//#define TRACK_14                                "14"

//#define GENERATE_AUDIT_REPORT                   "*AUDIT#"

//// firmware--------------
//#define ASK_VERSION                             "*0B123#"
//#define FIRMWARE_VERSION_SDIO                    "SDIO"
//#define FIRMWARE_VERSION_MTIS                    "MTIS"
//#define FIRMWARE_VERSION_TEVS                    "TEVS"
//#define FIRMWARE_VERSION_ENSU                    "ENSU"

//// soft reset
//#define RESET                                   "*0ARST#"
//#define RESET_REPORT                            "ACG-INS"
//#define RESET_COUNTER                           "*0INIT#"

//// card type
//#define CARD_INIT_ENCODER                       "*0ZENC#"
//#define CARD_INIT_TIMER                         "*0ZTME#"
//#define CARD_INIT_TIMER_AND_ENCODER             "*0ZTEN#"

// ack
//#define ACK                                     "*0\x06"
//#define ALARM_ON_OFF                            "*IZA"
//#define SET_SDIO_ALARM                          "*IACAE#"
//#define RESET_SDIO_ALARM                        "*IACAD#"

//// error/interlock
//#define MACHINE_STOP_INTERLOCK                  "M"
//#define MACHINE_STOP_NON_RESUMABLE_INTERLOCK    "*ERR"

//// inspection control
//#define START_INSPECTION                        "*0MRR0#"
//#define STOP_INSPECTION                         "*0OSS1#"

////motor drive -------------------------------
////type
//#define DRIVE_ALLENBRADLY                       "*D?RAB#"
//#define DRIVE_DANFOSS                           "*D?RDF#"

////control drive
//#define MOTOR_STOP                              "*0e000#"
//#define MOTOR_START                             "*0e111#"

//#define MOTOR1_SPEED                            "*S:"
//#define MOTOR2_SPEED                            "*S~"
//#define MOTOR3_SPEED                            "*S3"
//#define MOTOR4_SPEED                            "*S4"
//#define MOTOR5_SPEED                            "*S5"
//#define MOTOR6_SPEED                            "*S6"

//#define ONE_MM_ENCODER_PULSES                   "*eU"

//// operating mode
//#define APPLICATION_OPERATING_MODE                          "BMOD#"
//#define OPERATING_IN_INSPECTION_MODE                        "*1"
//#define OPERATING_IN_TEACH_MODE                             "*2"
//#define OPERATING_IN_FLUSH_MODE                             "*3"
//#define OPERATING_IN_WEIGHTING_SYSTEM_SERVICE_MODE          "*4"
//#define OPERATING_IN_WEIGHTING_DYNAMIC_COMPENSATION_MODE    "*5"
//#define OPERATING_IN_INSPECTION_WITH_WEIGHT_MODE            "*A"
//#define OPERATING_IN_INSPECTION_WITHOUT_WEIGHT_MODE         "*B"
//#define OPERATING_IN_INSPECTION_ONLY_WEIGHT_MODE            "*C"
//#define OPERATING_IN_FLUSH_OFFSET_MODE                      "*6"

//#define COMBINED_MACHINE_READY_OUTPUT           "*0ZCM" // remove

//// Default polarity
//#define SET_POLARITY_HIGH                       "G111#"
//#define SET_POLARITY_LOW                        "G000#"

//// clock empty polarity
//#define SET_CLOCK_EMPTY_POLARITY_HIGH_REJECT    "*1G444#"
//#define SET_CLOCK_EMPTY_POLARITY_HIGH_ACCEPT    "*0G444#"

//// on accept
//#define SET_ON_ACCEPT                           "G222#"
//#define SET_ON_REJECT                           "G333#"

////rejection type
//#define PLCREJECTION_CMD                        "TAAA#"
//#define REJECTATONCE_CMD                        "TBBB#"
//#define COMBINED_OUTPUT_AND_LOGIC               "TGG1#" // combined output AND logic
//#define COMBINED_OUTPUT_OR_LOGIC                "TGG0#" // combined output OR logic
//#define COMBINED_SENSORCOUNT_REJECTION_CMD      "TSSS#"
//#define COMBINED_SENSORCOUNT_AND_REJECTION_CMD  "TSS1#" // sensor count combined output AND logic
//#define COMBINED_SENSORCOUNT_OR_REJECTION_CMD   "TSS0#" // sensor count combined output OR logic

//#define WEIHING_SYSTEM_REJECTION_CMD            "TEEE#"
//#define CLOCKREJECTION_CMD                      "TIII#"
//#define STOPONREJECT_CMD                        "TMST#"
//#define MTISREJECT_CMD                          "TMTI#"
//#define UV_SENSOR_REJECTION_CMD                 "TLLL#"

//#define PLCCLOSE_CMD                            "*PLCCL#"

//#define MPT_REJECT_BY_SDIO_CMD                  "MPTR"
//#define MPT_REJECT_BY_SDIO_CMD_1                "M#"
//#define REJECTED_BY_SDIO_CMD                    "*RO"

//#define VERIFICATION_FAILED_ID                  "*VF"

//#define PLC_REPORT_BY_SDIO_CMD                  "r"

//// rejection mode
//#define REJECTION_MODE_INFINITE                 "INF#"
//#define REJECTION_MODE_OVERWRITE                "OVW#"
//#define REJECTION_MODE_FIXED                    "FIX#"

////SDIO veriables
//#define MT_BATCH_CONFIGURATION_2                "A"
//#define MT_BATCH_TOLERANCE_2                    "B"
//#define MT_BATCH_COMBINED_OUTPUT_2              "C"
//#define NUMBER_OF_TRACKS_1                      'B'
//#define NUMBER_OF_TRACKS_2                      "O"
//#define OFFSET                                  'X'
//#define REF_TOREJECT_OFFSET                     "O"
//#define INITIAL_DELAY                           'a'
//#define AIR_INITIAL_DELAY                       "A"
//#define REJECTION_SENSOR_INITIAL_DELAY          "B"
//#define SENSOR_OFFSET_DELAY                     'V'
//#define REJECTION_SENSOR_TO_UV1_SENSOR_DISTANCE "U"
//#define REJECTION_SENSOR_TO_UV2_SENSOR_DISTANCE "V"
//#define INACTIVE_TIME                           'S'
//#define CLOCK_EMPTY_INACTIVE_TIME               "F"
//#define LOAD_CELL_SENSOR_INACTIVE_TIME          "G"
//#define CARTON_JAMMING_TIME_A                   "J"
//#define REJBINFULLVERIFICATION_TIME_OUT_ENSURA  "B"
//#define CARTON_JAMMING_REJE_BIN_FULL_TIME       'Q'
//#define HOLD_TIME                               'E'
//#define AIR_HOLD_TIME                           "A"
//#define REJECTION_MODE                          '>'
//#define LIGHT_ON_TIME                           'C'
//#define REJVERIFICATION_TIME_OUT                'Y'
//#define REJBINFULLVERIFICATION_TIME_OUT         'W'
//#define ACPTVERIFICATION_TIME_OUT               'b'
//#define MACHINE_STOP_REJECT_COUNT               'h'
//#define MACHINE_STOP_ACCEPT_COUNT               'g'

//// verification
//#define ENABLE_REJECTION_VERIFICATION           "TVR1#"
//#define DISSABLE_REJECTION_VERIFICATION         "TVR0#"

//#define ENABLE_ACCEPTETANCE_VERIFICATION        "TVA1#"
//#define DISSABLE_ACCEPTETANCE_VERIFICATION      "TVA0#"

//#define ENABLE_REJECTION_BINFULL_VERIFICATION   "TBF1#"
//#define DISSABLE_REJECTION_BINFULL_VERIFICATION "TBF0#"

//#define ENABLE_REJECTION_BINFULL_VERIFICATION_ENSURA   "*IZB11#"
//#define DISSABLE_REJECTION_BINFULL_VERIFICATION_ENSURA "*IZB00#"

//#define ENABLE_UV_LABLE_VERIFICATION            "TLLL#"

//#define ENABLE_CARTON_JAMMING                   "*IZJ11#"
//#define DISSABLE_CARTON_JAMMING                 "*IZJ00#"

//#define ENABLE_REJECTION_MISMATCH               "*1TRJ1#"
//#define DISSABLE_REJECTION_MISMATCH             "*1TRJ0#"

//#define CONTINUOUS_CARTON_ENABLE                "Z4FF#"
//#define CONTINUOUS_CARTON_DISSABLE              "Z400#"
//#define CONTINUOUS_CARTON_TEACH_ENABLE          "Z444#"
//#define CONTINUOUS_CARTON_TEACH_DISSABLE        "Z4TD#"
//#define CONTINUOUS_CARTON_RISING_EDGE           "TSFF#"
//#define CONTINUOUS_CARTON_FALLING_EDGE          "TS00#"
//#define CONTINUOUS_CARTON_TOLERANCE             "*FU"
//#define CONTINUOUS_CARTON_SET_SIZE              "*AU"
//#define CONTINUOUS_CARTON_GET_SIZE              "*WU"

//#define PRODUCT_SENSOR_TO_REJECTION_SENSOR_DISTANCE "*1s"

////IO test-------------
//#define DISABLE_PLC_SERVICE_MODE                "*0SERT#"
//#define ENABLE_PLC_SERVICE_MODE                 "*0SERF#"

////output
//#define IO_ON                                   "*po1"
//#define IO_OFF                                  "*po0"
////input
//#define START_INPUT_SCAN                        "*1ZIP1#"
//#define STOP_INPUT_SCAN                         "*1ZIP0#"
//#define INPUT_SCAN_DATA                         "*1Z"
//// camera live on
//#define CAM_LIVE_ON                             "Nddd#"
//#define NO_OF_CAMERA_CONFIGURED1                 'C'
//#define NO_OF_CAMERA_CONFIGURED2                 "N"

//// resut/pass/fail
//#define RESULT_CMD_PC_TO_SDIO                   'R'
//#define RESULT_CMD_SDIO_TO_PC                   'r'
//#define TRIGGER_ID_CMD                          'E'
//#define ACCEPT_JOB                              "F#"
//#define REJECT_JOB                              "0#"

//// accpt/reject/queue empty/trigger counts
//#define GET_JOB_TRIGGERED_COUNT                 'U'
//#define GET_LOAD_SENSOR_S1_TRIGGER_COUNT        's'
//#define GET_LOAD_SENSOR_S2_TRIGGER_COUNT        'r'
//#define GET_JOB_ACCEPTED_COUNT                  'c'
//#define GET_JOB_REJECTED_COUNT                  'd'
//#define GET_JOB_RESULT_MISSED_COUNT             'f'
//#define GET_JOB_GAP_COUNT                       '&'
//#define GET_JOB_REJECTION_SENSOR_COUNT          '@'
//#define GET_JOB_UV_SENSOR_COUNT                 '!'

//// input
//#define CAMERA_TRIGGER_IN                       "*CIM"
//#define VERIFY_TRIGGER_IN                       "*VIR"
//#define VERIFY_UV_IN                            "*UIV"
//#define LOAD_CELL_IN                            "*WI"
//#define LOAD_CELL1_IN                           "S"
//#define LOAD_CELL2_IN                           "R"
//#define REJECTION_SENSOR_COMBO_MODE_TRIGGER_IN  "*RIS1"
//#define REJECTION_SENSOR_ENCODER_MODE_TRIGGER_IN "*RIJ1"
//#define ENSURA_REJECTION_SENSOR_TRIGGER_IN      "*BIF1"
//#define CAMERA_INPUT2_TRIGGER                   "*CIM2"
//#define ALARM_TRIGGER_IN                        "*AIM"
//#define CLOCK_TRIGGER_IN                        "*CIS"
//#define CARTON_JAM_TRIGGER_IN                   "*CIJ"
//#define REJECTION_MISMATCH_TRIGGER_IN           "*SIR"

////parameter commands
//#define HBM_RESULT_LOAD_CELL_SDIO_TO_PC         '<'
//#define HBM_WEIGHT_CONFIGURATION_COMMAND        'L'
//#define UPPER_WEIGHT_ID                         "U"
//#define LOWER_WEIGHT_ID                         "L"
//#define AVERAGE_WEIGHT_ID                       "A"
//#define TARGET_WEIGHT_ID                        "T"
//#define NUMBER_OF_SAMPLES_ID                    "S"
//#define DYNAMIC_COMPENSATION_FACTOR_ID          "F"
//#define DYNAMIC_COMPENSATION_RANGE_ID           "R"
//#define NOMINAL_WEIGHT_ID                       "N"
//#define CARTON_WIDTH_ID                         "0"
//#define ASF_SET_ID                              "1"
//#define ICR_SET_ID                              "2"
//#define FMD_SET_ID                              "3"
//#define HSM_SET_ID                              "4"
//#define ASF_GET_ID                              "5"
//#define ICR_GET_ID                              "6"
//#define FMD_GET_ID                              "7"
//#define HSM_GET_ID                              "8"
//#define CMD_TARING_HBM_WLTAR                    "*WLTAR#"
//#define CMD_TARING_HBM_XLTAR                    "*XLTAR#"
//#define VIPOTEC_RESULT_LOAD_CELL_SDIO_TO_PC     '|'
//#define VIPOTEC_WEIGHT_CONFIGURATION_COMMAND    'W'
//#define CMD_TARING_VIPOTEC                      "T"       // + count (5000)
//#define CMD_STATIC_HBM_WEIGHT                   "*MLSV?#"
//#define CMD_DYNAMIC_HBM_WEIGHT                  "*LLAVG#"
//#define CMD_GET_DYNAMIC_VIPOTEC_WEIGHT          "*GW123#"
//#define CMD_GET_STATIC_VIPOTEC_WEIGHT           "w"       // + count (5000)
//#define CMD_CALIBRATE_WEIGHT_ID                 "*CLALW#"
//#define CMD_LOADCELL_VERSION                    "*BLIDN#"
//#define CMD_SET_PASSWORD                        "*PLSWD#"
//#define CMD_SET_UNIT_MEASURMENT                 "*ELNUG#"
//#define CMD_INPUT_MODE                          "*ILMD0#"
//#define CMD_SET_COEFFICIENT                     "*OLCOF#"
//#define CMD_SET_DECIMAL_FORMAT                  "*GLDEC#"
//#define CMD_FACTORY_SETTINGS                    "*DLTD0#"
//#define CMD_HBM_SAVE_EEPROM                     "*DLTD1#"
//#define CMD_DEAD_WEIGHT                         "*ZLDWT#"
//#define CMD_CALIBRATE_LOAD                      "*YLDWT#"
//#define CMD_HBM_SET_BAUDRATE                    "*QLBDR#"
//#define CMD_VIPOTEC_FILTER_COEFFICENT           "*QW"    // + count(000.000 to 000.996)
//#define CMD_VIPOTEC_FREQUENCE                   "*FW"    // + count(000.167 to 236.438)
//#define CMD_VIPOTEC_RING_BUFFER                 "R"      // + count(1 to 1000)
//#define CMD_VIPOTEC_SAVE_EEPROM                 "*SW123#"
//#define CMD_VIPOTEC_AUTO_ZERO_ENABLE            "J"    // 0 to 1
//#define CMD_VIPOTEC_AUTO_ZERO_PARAMETERS        "*YW"    // + <band time>,<trap edge> count(1 to 500),count(0.1 to 9.9)

//#define CARTON_WIDTH_WRT_TIME                   'C'
//#define CARTON_WRT_TIME                         "*CW"

//// responce
//#define HBM_WEIGHCELL_OPERATION_ERROR           "*<L?#"
//#define WIPOTEC_WEIGHCELL_OPERATION_ERROR       "*|WE"

//#define WIPOTEC_WEIGHCELL_SAVE_EEPROM_SUCCESS   "*|WE00#"

//#define WEIGHCELL_OPERATION_SUCCESS             "*<L0#"
//#define WEIGHCELL_DC_RAW_DATA                   "*<L|"
//#define WEIGHCELL_RESULT_POS                    "*<L+"
//#define WEIGHCELL_RESULT_NEG                    "*<L-"
//#define WEIGHCELL_RESULT_SPACE                  "*<L "
//#define WIPOTEC_WEIGHCELL_RESULT                "*|W"
//#define WEIGHCELL_DC_WEIGHT_ERROR               "*<L$"

//// parameters values
//#define ASF_SET_VALUE_STATIC                    9
//#define ASF_SET_VALUE_DYNAMIC                   6
//#define ICR_SET_VALUE                           0
//#define FMD_SET_VALUE                           1
//#define HSM_SET_VALUE                           0
//#define DEF_DYNAMIC_COMP_RANGE_SET_VALUE        50
//#define DEF_DYNAMIC_COMP_FACTOR_SET_VALUE       100000

#endif // COMMANDS_H

