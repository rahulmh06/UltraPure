#ifndef IO_SETTINGS_H
#define IO_SETTINGS_H

#define CFG_IO_DEF_SETTINGS_PORT_ID     "app_settings.app_io.def.settings.port_id"
#define CFG_IO_DEF_SETTINGS_BAUD_RATE   "app_settings.app_io.def.settings.baud_rate"

#define CFG_IO_LOG_COMMUNICATION        "app_settings.app_io.log_io_communication"
#define CFG_IO_LOG_HEARTBEAT            "app_settings.app_io.log_io_heart_beat"
#define CFG_IO_HEARTBEAT                "app_settings.app_io.io_heartbeat"
#define CFG_IO_REPLY_HEARTBEAT          "app_settings.app_io.io_reply_heartbeat"


//#define REJECTION_TYPE_1 "Reject At Once"
//#define REJECTION_TYPE_2 "PLC Rejection"
//#define REJECTION_TYPE_3 "Clock Rejection"
//#define REJECTION_TYPE_4 "Stop On Reject"
//#define REJECTION_TYPE_5 "MTIS Rejection"
//#define REJECTION_TYPE_6 "LIS Combined sensor count"
//#define REJECTION_TYPE_7 "ENSURA Combined sensor count"
//#define REJECTION_TYPE_8 "Combined output AND logic"
//#define REJECTION_TYPE_9 "Combined output OR logic"
//#define REJECTION_TYPE_10 "LIS Combined output AND logic"
//#define REJECTION_TYPE_11 "LIS Combined output OR logic"

//#define REJECTION_MODE_1 "Fixed"
//#define REJECTION_MODE_2 "Infinite"
//#define REJECTION_MODE_3 "Overwrite"

//#define NO  "No"
//#define YES "Yes"

//#define OUTPUT_ON_ACCEPT "set on accept"
//#define OUTPUT_ON_REJECT "set on reject"

//#define HIGH_ON_REJECT  "high on reject"
//#define HIGH_ON_ACCEPT  "high on accept"

//#define NO_OF_SDIO_INPUTS   16
//sdio card inputs supported.
//#define SDIO_8_INPUTS        "8"
//#define SDIO_16_INPUTS       "16"

//#define SDIO_8_OUTPUTS        "8"
//#define SDIO_18_OUTPUTS       "18"

//#define CFG_IO_ENABLE_MOCK_IO_MODE                          "app_settings.app_io.Mock_IO_mode"

//#define CFG_IO_NO_OF_SDIO_INPUTS                            "app_settings.app_io.settings.no_of_sdio_inputs"



////#define CFG_IO_DEF_SETTINGS_NUMBER_OF_TRACKS                "app_settings.app_io.def.settings.no_of_tracks"

//#define CFG_IO_SETTINGS_IO_TYPE                             "app_settings.app_io.settings.io_type"

//#define CFG_IO_SETTINGS_MT_BATCH_CONFIG                     "app_settings.app_io.def.settings.mt_batch_config"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_CONFIG                 "app_settings.app_io.def.settings.mt_batch_config_def"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_CONFIG_MIN             "app_settings.app_io.def.settings.mt_batch_config_min"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_CONFIG_MAX             "app_settings.app_io.def.settings.mt_batch_config_max"

//#define CFG_IO_SETTINGS_MT_BATCH_TOLERANCE                  "app_settings.app_io.def.settings.mt_batch_tolerance"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_TOLERANCE              "app_settings.app_io.def.settings.mt_batch_tolerance_def"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_TOLERANCE_MIN          "app_settings.app_io.def.settings.mt_batch_tolerance_min"
//#define CFG_IO_DEF_SETTINGS_MT_BATCH_TOLERANCE_MAX          "app_settings.app_io.def.settings.mt_batch_tolerance_max"

//#define CFG_IO_SETTINGS_PRODUCT_TO_REJECTION_SENCE_DISTANCE             "app_settings.app_io.def.settings.product_to_rejection_distance"
//#define CFG_IO_DEF_SETTINGS_PRODUCT_TO_REJECTION_SENCE_DISTANCE         "app_settings.app_io.def.settings.product_to_rejection_distance_def"
//#define CFG_IO_DEF_SETTINGS_PRODUCT_TO_REJECTION_SENCE_DISTANCE_MIN     "app_settings.app_io.def.settings.product_to_rejection_distance_min"
//#define CFG_IO_DEF_SETTINGS_PRODUCT_TO_REJECTION_SENCE_DISTANCE_MAX     "app_settings.app_io.def.settings.product_to_rejection_distance_max"

//#define CFG_IO_DEF_SETTINGS_IS_ENCODER_SUPPORTED            "app_settings.app_io.def.settings.is_encoder_supported"
//#define CFG_IO_DEF_SETTINGS_ENCODER_TYPE                    "app_settings.app_io.def.settings.encoder_type"

//#define CFG_IO_DEF_SETTINGS_ENCODER_PULSES_FOR_1MM          "app_settings.app_io.def.settings.encoder_pulses_for_1mm"
//#define CFG_IO_DEF_SETTINGS_NUMBER_OF_DRIVES                "app_settings.app_io.def.settings.number_of_drives"

//#define CFG_IO_DEF_SETTINGS_SDIO_MODE                       "app_settings.app_io.def.settings.sdio_mode"

//#define CFG_IO_SETTINGS_IS_CONT_CARTON_ENABLED              "app_settings.app_io.settings.is_continuous_carton_enabled"
//#define CFG_IO_DEF_SETTINGS_IS_CONT_CARTON_ENABLED          "app_settings.app_io.def.settings.is_continuous_carton_enabled"

//#define CFG_IO_SETTINGS_CONT_CARTON_EDGE                    "app_settings.app_io.settings.continuous_carton_edge"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_EDGE                "app_settings.app_io.def.settings.continuous_carton_edge"

//#define CFG_IO_SETTINGS_CONT_CARTON_SIZE                 "app_settings.app_io.settings.continuous_carton_size"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_SIZE             "app_settings.app_io.def.settings.continuous_carton_size"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_SIZE_MIN         "app_settings.app_io.def.settings.continuous_carton_size_min"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_SIZE_MAX         "app_settings.app_io.def.settings.continuous_carton_size_max"

//#define CFG_IO_SETTINGS_CONT_CARTON_TOLERANCE            "app_settings.app_io.settings.continuous_carton_tolerance"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_TOLERANCE        "app_settings.app_io.def.settings.continuous_carton_tolerance"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_TOLERANCE_MIN    "app_settings.app_io.def.settings.continuous_carton_tolerance_min"
//#define CFG_IO_DEF_SETTINGS_CONT_CARTON_TOLERANCE_MAX    "app_settings.app_io.def.settings.continuous_carton_tolerance_max"

//#define CFG_IO_SETTINGS_REJECTION_SENSOR_INITIAL_DELAY      "app_settings.app_io.def.settings.rejection_sensor_initial_delay"
//#define CFG_IO_SETTINGS_INITIAL_DELAY                       "app_settings.app_io.def.settings.initial_delay"
//#define CFG_IO_DEF_SETTINGS_INITIAL_DELAY                   "app_settings.app_io.def.settings.initial_delay_def"
//#define CFG_IO_DEF_SETTINGS_INITIAL_DELAY_MIN               "app_settings.app_io.def.settings.initial_delay_min"
//#define CFG_IO_DEF_SETTINGS_INITIAL_DELAY_MAX               "app_settings.app_io.def.settings.initial_delay_max"

//#define CFG_IO_SETTINGS_AIR_INITIAL_DELAY                   "app_settings.app_io.def.settings.air_initial_delay"
//#define CFG_IO_DEF_SETTINGS_AIR_INITIAL_DELAY               "app_settings.app_io.def.settings.air_initial_delay_def"
//#define CFG_IO_DEF_SETTINGS_AIR_INITIAL_DELAY_MIN           "app_settings.app_io.def.settings.air_initial_delay_min"
//#define CFG_IO_DEF_SETTINGS_AIR_INITIAL_DELAY_MAX           "app_settings.app_io.def.settings.air_initial_delay_max"

//#define CFG_IO_SETTINGS_OFFSET_DELAY                        "app_settings.app_io.def.settings.sensor_offset_delay"
//#define CFG_IO_DEF_SETTINGS_OFFSET_DELAY                    "app_settings.app_io.def.settings.sensor_offset_delay_def"
//#define CFG_IO_DEF_SETTINGS_OFFSET_DELAY_MIN                "app_settings.app_io.def.settings.sensor_offset_delay_min"
//#define CFG_IO_DEF_SETTINGS_OFFSET_DELAY_MAX                "app_settings.app_io.def.settings.sensor_offset_delay_max"

//#define CFG_IO_SETTINGS_INACTIVE_DELAY                      "app_settings.app_io.def.settings.inactive_time"
//#define CFG_IO_DEF_SETTINGS_INACTIVE_DELAY                  "app_settings.app_io.def.settings.inactive_time_def"
//#define CFG_IO_DEF_SETTINGS_INACTIVE_DELAY_MIN              "app_settings.app_io.def.settings.inactive_time_min"
//#define CFG_IO_DEF_SETTINGS_INACTIVE_DELAY_MAX              "app_settings.app_io.def.settings.inactive_time_max"

//#define CFG_IO_SETTINGS_HOLD_DELAY                          "app_settings.app_io.def.settings.hold_time"
//#define CFG_IO_DEF_SETTINGS_HOLD_DELAY                      "app_settings.app_io.def.settings.hold_time_def"
//#define CFG_IO_DEF_SETTINGS_HOLD_DELAY_MIN                  "app_settings.app_io.def.settings.hold_time_min"
//#define CFG_IO_DEF_SETTINGS_HOLD_DELAY_MAX                  "app_settings.app_io.def.settings.hold_time_max"

//#define CFG_IO_SETTINGS_AIR_HOLD_DELAY                      "app_settings.app_io.def.settings.air_hold_time"
//#define CFG_IO_DEF_SETTINGS_AIR_HOLD_DELAY                  "app_settings.app_io.def.settings.air_hold_time_def"
//#define CFG_IO_DEF_SETTINGS_AIR_HOLD_DELAY_MIN              "app_settings.app_io.def.settings.air_hold_time_min"
//#define CFG_IO_DEF_SETTINGS_AIR_HOLD_DELAY_MAX              "app_settings.app_io.def.settings.air_hold_time_max"

//#define CFG_IO_DEF_SETTINGS_REJECTION_LOGIC                 "app_settings.app.io.rejection_type"
//#define CFG_IO_DEF_SETTINGS_REJECTION_MODE                  "app_settings.app.io.rejection_mode"
//#define CFG_IO_DEF_SETTINGS_OUTPUT_POLARITY                 "app_settings.app.io.polarity"
//#define CFG_IO_DEF_SETTINGS_OUTPUT_ON_ACCEPT_OR_REJECT      "app_settings.app.io.output"

//#define CFG_IO_SETTINGS_LIGHT_ONTIME                        "app_settings.app_io.def.settings.light_on_time"
//#define CFG_IO_DEF_SETTINGS_LIGHT_ONTIME                    "app_settings.app_io.def.settings.light_on_time_def"
//#define CFG_IO_DEF_SETTINGS_LIGHT_ONTIME_MIN                "app_settings.app_io.def.settings.light_on_time_min"
//#define CFG_IO_DEF_SETTINGS_LIGHT_ONTIME_MAX                "app_settings.app_io.def.settings.light_on_time_max"

//#define CFG_IO_SETTINGS_MACHINE_STOP_REJECT_COUNT           "app_settings.app_io.def.settings.machine_stop.reject_count"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_REJECT_COUNT       "app_settings.app_io.def.settings.machine_stop.reject_count_def"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_REJECT_COUNT_MIN   "app_settings.app_io.def.settings.machine_stop.reject_count_min"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_REJECT_COUNT_MAX   "app_settings.app_io.def.settings.machine_stop.reject_count_max"

//#define CFG_IO_SETTINGS_MACHINE_STOP_ACCEPT_COUNT           "app_settings.app_io.def.settings.machine_stop.accept_count"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_ACCEPT_COUNT       "app_settings.app_io.def.settings.machine_stop.accept_count_def"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_ACCEPT_COUNT_MIN   "app_settings.app_io.def.settings.machine_stop.accept_count_min"
//#define CFG_IO_DEF_SETTINGS_MACHINE_STOP_ACCEPT_COUNT_MAX   "app_settings.app_io.def.settings.machine_stop.accept_count_max"

//#define CFG_IO_SETTINGS_REJECTION_VERIFY                    "app_settings.app_io.def.settings.rejection_verification"
//#define CFG_IO_DEF_SETTINGS_REJECTION_VERIFY                "app_settings.app_io.def.settings.rejection_verification_def"
//#define CFG_IO_SETTINGS_REJECTION_VERIFY_TOUT               "app_settings.app_io.def.settings.rejection_verification_timeout"
//#define CFG_IO_DEF_SETTINGS_REJECTION_VERIFY_TOUT           "app_settings.app_io.def.settings.rejection_verification_timeout_def"
//#define CFG_IO_DEF_SETTINGS_REJECTION_VERIFY_TOUT_MIN       "app_settings.app_io.def.settings.rejection_verification_timeout_min"
//#define CFG_IO_DEF_SETTINGS_REJECTION_VERIFY_TOUT_MAX       "app_settings.app_io.def.settings.rejection_verification_timeout_max"

//#define CFG_IO_SETTINGS_REJECTION_BINFULL_VERIFY            "app_settings.app_io.def.settings.rejection_binfull_verification"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY        "app_settings.app_io.def.settings.rejection_binfull_verification_def"
//#define CFG_IO_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT       "app_settings.app_io.def.settings.rejection_binfull_verification_timeout"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT   "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_def"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_MIN   "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_min"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_MAX   "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_max"

//#define CFG_IO_SETTINGS_ACCEPTANCE_VERIFY                   "app_settings.app_io.def.settings.acceptance_verification"
//#define CFG_IO_DEF_SETTINGS_ACCEPTANCE_VERIFY               "app_settings.app_io.def.settings.acceptance_verification_def"
//#define CFG_IO_SETTINGS_ACCEPTANCE_VERIFY_TOUT              "app_settings.app_io.def.settings.acceptance_verification_tout"
//#define CFG_IO_DEF_SETTINGS_ACCEPTANCE_VERIFY_TOUT          "app_settings.app_io.def.settings.acceptance_verification_tout_def"
//#define CFG_IO_DEF_SETTINGS_ACCEPTANCE_VERIFY_TOUT_MIN      "app_settings.app_io.def.settings.acceptance_verification_tout_min"
//#define CFG_IO_DEF_SETTINGS_ACCEPTANCE_VERIFY_TOUT_MAX      "app_settings.app_io.def.settings.acceptance_verification_tout_max"

//#define CFG_IO_SETTINGS_OFFSET                              "app_settings.app_io.def.settings.offset"
//#define CFG_IO_DEF_SETTINGS_OFFSET                          "app_settings.app_io.def.settings.offset_def"
//#define CFG_IO_DEF_SETTINGS_OFFSET_MIN                      "app_settings.app_io.def.settings.offset_min"
//#define CFG_IO_DEF_SETTINGS_OFFSET_MAX                      "app_settings.app_io.def.settings.offset_max"

//#define CFG_IO_SETTINGS_FLUSH_OFFSET                        "app_settings.app_io.def.settings.flush_offset"
//#define CFG_IO_DEF_SETTINGS_FLUSH_OFFSET                    "app_settings.app_io.def.settings.flush_offset_def"
//#define CFG_IO_DEF_SETTINGS_FLUSH_OFFSET_MIN                "app_settings.app_io.def.settings.flush_offset_min"
//#define CFG_IO_DEF_SETTINGS_FLUSH_OFFSET_MAX                "app_settings.app_io.def.settings.flush_offset_max"

//#define CFG_IO_SETTINGS_DRIVE_SPEED_INDEX                   "app_settings.app_io.settings.drive_speed_index"
//#define CFG_IO_SETTINGS_DEF_DRIVE_SPEED_INDEX               "app_settings.app_io.settings.def.drive_speed_index"

//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_MIN                 "app_settings.app_io.def.settings.drive_speed_min"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_MAX                 "app_settings.app_io.def.settings.drive_speed_max"

//#define CFG_IO_SETTINGS_DRIVE_SPEED_1                       "app_settings.app_io.settings.drive_speed"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_1                   "app_settings.app_io.def.settings.drive_speed"
//#define CFG_IO_SETTINGS_DRIVE_SPEED_2                       "app_settings.app_io.settings.drive_speed_2"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_2                   "app_settings.app_io.def.settings.drive_speed_2"
//#define CFG_IO_SETTINGS_DRIVE_SPEED_3                       "app_settings.app_io.settings.drive_speed_3"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_3                   "app_settings.app_io.def.settings.drive_speed_3"
//#define CFG_IO_SETTINGS_DRIVE_SPEED_4                       "app_settings.app_io.settings.drive_speed_4"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_4                   "app_settings.app_io.def.settings.drive_speed_4"
//#define CFG_IO_SETTINGS_DRIVE_SPEED_5                       "app_settings.app_io.settings.drive_speed_5"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_5                   "app_settings.app_io.def.settings.drive_speed_5"
//#define CFG_IO_SETTINGS_DRIVE_SPEED_6                       "app_settings.app_io.settings.drive_speed_6"
//#define CFG_IO_DEF_SETTINGS_DRIVE_SPEED_6                   "app_settings.app_io.def.settings.drive_speed_6"

//#define CFG_IO_COMBINED_EMERGENCY_STOP_OUTPUT               "app_settings.app_io.combined_emergency_stop_output"
////SDIO input configuration----------------------------

//#define CFG_SDIO_TRG_CAM_TRIGGER                            "app_settings.app_io.input.cam.stn"
//#define CFG_SDIO_VERFY_TRIGGER                              "app_settings.app_io.input.vfy.stn"

//// SDIO Load cell make----------------------------------
//#define CFG_SDIO_LOADCELL_MAKE                              "app_settings.app_io.loadcell_make"

//#define CFG_SDIO_MTIS_NO_OF_TRACKS                          "app_settings.app_io.mtis_no_of_tracks"
//#define CFG_SDIO_MTIS_COMBINED_OUTPUT                       "app_settings.app_io.mtis_combined_output"

////combined sensor logic input----------------
//#define CFG_SDIO_UV1_SENSOR_INPUT                         "app_settings.app_io.input.uv1_sensor"
//#define CFG_SDIO_UV2_SENSOR_INPUT                         "app_settings.app_io.input.uv2_sensor"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV1_SENSOR_DISTANCE  "app_settings.app_io.input.rejection_to_uv1_sensor_distance"
//#define CFG_SDIO_DEF_REJECTION_SENSOR_TO_UV1_SENSOR_DISTANCE  "app_settings.app_io.def.rejection_to_uv1_sensor_distance"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV1_SENSOR_DISTANCE_MIN  "app_settings.app_io.input.rejection_to_uv1_sensor_distance_min"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV1_SENSOR_DISTANCE_MAX  "app_settings.app_io.input.rejection_to_uv1_sensor_distance_max"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV2_SENSOR_DISTANCE      "app_settings.app_io.input.rejection_to_uv2_sensor_distance"
//#define CFG_SDIO_DEF_REJECTION_SENSOR_TO_UV2_SENSOR_DISTANCE  "app_settings.app_io.def.rejection_to_uv2_sensor_distance"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV2_SENSOR_DISTANCE_MIN  "app_settings.app_io.input.rejection_to_uv2_sensor_distance_min"
//#define CFG_SDIO_REJECTION_SENSOR_TO_UV2_SENSOR_DISTANCE_MAX  "app_settings.app_io.input.rejection_to_uv2_sensor_distance_max"
//#define CFG_SDIO_CAMERA_SENSOR2_INPUT                     "app_settings.app_io.input.camera_sensor2"
//#define CFG_SDIO_CAMERA_SENSOR2_INACTIVE_INTERVAL         "app_settings.app_io.input.camera_sensor2_inactive_interval"
//#define CFG_SDIO_DEF_CAMERA_SENSOR2_INACTIVE_INTERVAL     "app_settings.app_io.def.camera_sensor2_inactive_interval"
//#define CFG_SDIO_CAMERA_SENSOR2_INACTIVE_INTERVAL_MIN     "app_settings.app_io.input.camera_sensor2_inactive_interval_min"
//#define CFG_SDIO_CAMERA_SENSOR2_INACTIVE_INTERVAL_MAX     "app_settings.app_io.input.camera_sensor2_inactive_interval_max"
//#define CFG_SDIO_REJECTION_SENSOR_INPUT                   "app_settings.app_io.input.rejection_sensor"
//#define CFG_SDIO_REJECTION_SENSOR_INACTIVE_INTERVAL       "app_settings.app_io.input.rejection_sensor_inactive_interval"
//#define CFG_SDIO_DEF_REJECTION_SENSOR_INACTIVE_INTERVAL   "app_settings.app_io.def.rejection_sensor_inactive_interval"
//#define CFG_SDIO_REJECTION_SENSOR_INACTIVE_INTERVAL_MIN   "app_settings.app_io.input.rejection_sensor_inactive_interval_min"
//#define CFG_SDIO_REJECTION_SENSOR_INACTIVE_INTERVAL_MAX   "app_settings.app_io.input.rejection_sensor_inactive_interval_max"
//#define CFG_SDIO_REFERANCE_TO_REJECTION_SENSOR_OFFSET     "app_settings.app_io.input.referance_to_rejection_sensor_offset"
//#define CFG_SDIO_DEF_REFERANCE_TO_REJECTION_SENSOR_OFFSET "app_settings.app_io.def.referance_to_rejection_sensor_offset"
//#define CFG_SDIO_REFERANCE_TO_REJECTION_SENSOR_OFFSET_MIN "app_settings.app_io.input.referance_to_rejection_sensor_offset_min"
//#define CFG_SDIO_REFERANCE_TO_REJECTION_SENSOR_OFFSET_MAX "app_settings.app_io.input.referance_to_rejection_sensor_offset_max"


//#define CFG_SDIO_LOAD_CELL1_SENSOR_INPUT                    "app_settings.app_io.input.loadcell1_sensor"
//#define CFG_SDIO_LOAD_CELL2_SENSOR_INPUT                    "app_settings.app_io.input.loadcell2_sensor"
//#define CFG_SDIO_LOAD_CELL_INACTIVE_INTERVAL                "app_settings.app_io.input.loadcell_inactive_interval"
//#define CFG_SDIO_DEF_LOAD_CELL_INACTIVE_INTERVAL            "app_settings.app_io.input.loadcell_inactive_interval_def"
//#define CFG_SDIO_LOAD_CELL_INACTIVE_INTERVAL_MIN            "app_settings.app_io.input.loadcell_inactive_interval_min"
//#define CFG_SDIO_LOAD_CELL_INACTIVE_INTERVAL_MAX            "app_settings.app_io.input.loadcell_inactive_interval_max"

//#define CFG_SDIO_LOAD_REJECTION_BIN_FULL_SENSOR_INPUT_ENSURA           "app_settings.app_io.input.rejection_bin_full_sensor_ensura"
//#define CFG_IO_SETTINGS_REJECTION_BINFULL_VERIFY_ENSURA                "app_settings.app_io.def.settings.rejection_binfull_verification_ensura"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_ENSURA            "app_settings.app_io.def.settings.rejection_binfull_verification_def_ensura"
//#define CFG_IO_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_ENSURA           "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_ensura"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_ENSURA       "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_def_ensura"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_MIN_ENSURA   "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_min_ensura"
//#define CFG_IO_DEF_SETTINGS_REJECTION_BINFULL_VERIFY_TOUT_MAX_ENSURA   "app_settings.app_io.def.settings.rejection_binfull_verification_timeout_max_ensura"

//#define CFG_SDIO_CARTON_WIDTH                              "app_settings.app_io.carton_width"
//#define CFG_SDIO_DEF_CARTON_WIDTH                          "app_settings.app_io.carton_width_def"
//#define CFG_SDIO_CARTON_WIDTH_MIN                          "app_settings.app_io.carton_width_min"
//#define CFG_SDIO_CARTON_WIDTH_MAX                          "app_settings.app_io.carton_width_max"

//#define CFG_SDIO_ENABLE_CHECK_WEIGHT                       "app_settings.app_io.enable_check_weight"
//#define CFG_SDIO_ENABLE_CHECK_LABEL                        "app_settings.app_io.enable_check_label"
//#define CFG_SDIO_ENABLE_CHECK_FLUSH_OFFSET                 "app_settings.app_io.enable_check_flush_offset"
//#define CFG_SDIO_ENABLE_CHECK_TAMPER_EVIDENT               "app_settings.app_io.enable_check_tamper_evident"
//#define CFG_ENABLE_REFERANCING                             "app_settings.app_io.enable_referancing"
//#define CFG_ENABLE_ONLYINSPECT                             "app_settings.app_io.enable_only_inspect"
//#define CFG_DISPLAY_MACHINE_STATUS                         "app_settings.app_io.dispaly_machine_status"

//#define CFG_SDIO_TARGET_WEIGHT                              "app_settings.app_io.target_weight"
//#define CFG_SDIO_DEF_TARGET_WEIGHT                          "app_settings.app_io.target_weight_def"
//#define CFG_SDIO_TARGET_WEIGHT_MIN                          "app_settings.app_io.target_weight_min"
//#define CFG_SDIO_TARGET_WEIGHT_MAX                          "app_settings.app_io.target_weight_max"

//#define CFG_SDIO_TARGET_WEIGHT_UP_OFFSET                    "app_settings.app_io.target_weight_up_offset"
//#define CFG_SDIO_DEF_TARGET_WEIGHT_UP_OFFSET                "app_settings.app_io.target_weight_def_up_offset"
//#define CFG_SDIO_TARGET_WEIGHT_UP_OFFSET_MIN                "app_settings.app_io.target_weight_up_offset_min"
//#define CFG_SDIO_TARGET_WEIGHT_UP_OFFSET_MAX                "app_settings.app_io.target_weight_up_offset_max"

//#define CFG_SDIO_TARGET_WEIGHT_DN_OFFSET                    "app_settings.app_io.target_weight_dn_offset"
//#define CFG_SDIO_DEF_TARGET_WEIGHT_DN_OFFSET                "app_settings.app_io.target_weight_def_dn_offset"
//#define CFG_SDIO_TARGET_WEIGHT_DN_OFFSET_MIN                "app_settings.app_io.target_weight_dn_offset_min"
//#define CFG_SDIO_TARGET_WEIGHT_DN_OFFSET_MAX                "app_settings.app_io.target_weight_dn_offset_max"

////#define CFG_SDIO_NO_OF_WEIGHT_READINGS                      "app_settings.app_io.no_of_weight_readings"
////#define CFG_SDIO_DEF_NO_OF_WEIGHT_READINGS                  "app_settings.app_io.def.no_of_weight_readings"
////#define CFG_SDIO_NO_OF_WEIGHT_AVERAGE_READINGS              "app_settings.app_io.no_of_weight_average_readings"
////#define CFG_SDIO_DEF_NO_OF_WEIGHT_AVERAGE_READINGS          "app_settings.app_io.def.no_of_weight_average_readings"
//#define CFG_SDIO_WEIGHT_COMPENSATION_FACTOR                 "app_settings.app_io.weight_compensation_factor"
//#define CFG_SDIO_DEF_WEIGHT_COMPENSATION_FACTOR             "app_settings.app_io.def.weight_compensation_factor"

//#define CFG_SDIO_CLOCK_SENSOR_INPUT                         "app_settings.app_io.input.clock_senc"
//#define CFG_SDIO_CLOCK_POLARITY                             "app_settings.app_io.input.clock_polarity"
//#define CFG_SDIO_CLOCK_INACTIVE_INTERVAL                    "app_settings.app_io.input.clock_inactive_interval"
//#define CFG_SDIO_CLOCK_INACTIVE_INTERVAL_MIN                "app_settings.app_io.input.clock_inactive_interval_min"
//#define CFG_SDIO_CLOCK_INACTIVE_INTERVAL_MAX                "app_settings.app_io.input.clock_inactive_interval_max"

////#define CFG_SDIO_REJECTION_SENSOR_TRIGGER                   "app_settings.app_io.input.rej_senc.stn"

//#define CFG_SDIO_CARTON_JAMMING_ENABLE                      "app_settings.app_io.carton.jamming.enable"
//#define CFG_SDIO_CARTON_JAMMING_SENSOR_TRIGGER              "app_settings.app_io.input.carton.jamming"
//#define CFG_SDIO_CARTON_JAMMING_TOUT                        "app_settings.app_io.input.carton_jamming_tout"
//#define CFG_SDIO_CARTON_JAMMING_TOUT_MIN                    "app_settings.app_io.input.carton_jamming_tout_min"
//#define CFG_SDIO_CARTON_JAMMING_TOUT_MAX                    "app_settings.app_io.input.carton_jamming_tout_max"

//#define CFG_SDIO_REJECTION_MISMATCH_ENABLE                  "app_settings.app_io.rejection_mismatsc.enable"
//#define CFG_SDIO_REJECTION_MISMATCH_SENSOR_TRIGGER          "app_settings.app_io.input.rejection_mismatsc"

//#define CFG_SDIO_FLUSHING_ENABLE                            "app_settings.app_io.flushing.enable"

//#define CFG_SDIO_INTLK_ALARM_TYPES                          "app_settings.app_io.input.alarm.message"
//#define CFG_SDIO_INTLK_ALARM_TRIGGER                        "app_settings.app_io.input.alarm.trigger"
//#define CFG_SDIO_INTLK_ALARM_ENABLE                         "app_settings.app_io.input.alarm.enable"

//// alarm Id message map----------------
////#define CFG_SDIO_ALARM_ID_MESSAGE                           "app_settings.app_io.alarm.message"
////#define CFG_SDIO_INFO_ID_MESSAGE                            "app_settings.app_io.info.message"

//#define CFG_SDIO_INFO_TO_DISP_MESSAGE_MAP                     "app_settings.app_io.io_info_to_message"
//#define DISP_MESSAGE_TO_CFG_SDIO_INFO_MAP                     "app_settings.app_io.message_to_io_info"

//#define CFG_SDIO_ALARM_TO_DISP_MESSAGE_MAP                    "app_settings.app_io.io_alarm_to_messag"
//#define DISP_MESSAGE_TO_CFG_SDIO_ALARM_MAP                    "app_settings.app_io.message_to_io_alarm"

//// PLC------------------
//#define CFG_REMOTE_LOGIN_PLC_ADDR                              "app_settings.global.plc_server_addr"
//#define CFG_REMOVE_LOGIN_PLC_PORT                              "app_settings.global.plc_server_port"

#endif // IO_SETTINGS_H

