/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef SBDT_ALGO_H_
#define SBDT_ALGO_H_


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>


#define STRING_STATUS "*STATUS*"
#define STRING_WARNING "*WARNING*"
#define STRING_CRITICAL "*CRITICAL*"
#define STRING_TEMPERATURE "TEMPERATURE"
#define STRING_RE_CHARGE "RE-CHARGE"
#define STRING_BATTERY "BATTERY"
#define STRING_VOLTAGE "VOLTAGE"
#define STRING_LOW "LOW"
#define STRING_HIGH "HIGH"
#define STRING_VOLTS "Volts"
#define STRING_AMPS "Amps"
#define STRING_SECONDS "Seconds"
#define STRING_WATTS "Watts"
#define STRING_DBM "dBm"
#define STRING_DBA_SPL "dBA SPL"
#define STRING_DEG_OFF_OF_VERTICAL "Deg. off of Vertical"
#define STRING_DEG_OFF_OF_HORIZONTAL "Deg. off of Horizontal"
#define STRING_GPS_COORD "GPS Coordinates"
#define STRING_LUX "Lux"
#define STRING_CANDELA "Candela"
#define STRING_GAUSS "Guass"
#define STRING_TESLA "Tesla"
#define STRING_PSI "PSI"
#define STRING_PASCAL "Pa"
#define STRING_METERS "Meters"
#define STRING_METER_PER_SECOND "Meters / Second"
#define STRING_METER_PER_SECOND_SQ "Meters / Second2"
#define STRING_GRAMS "grams"
#define STRING_MG "mg"
#define STRING_NEWTON "Newton"
#define STRING_KILOGRAM "Kilogram"
#define STRING_ACCEL_EVENTS "Acceleration Events"
#define STRING_TEMP_EVENTS "Temperature Events"
#define STRING_RATE_EVENTS "Rate Events"
#define STRING_PRESSURE_EVENTS "Pressure Events"
#define STRING_ALTITUDE_EVENTS "Altitude Events"
#define STRING_MAGNETIC_EVENTS "Magnetic Events"
#define STRING_PPM "PPM"
#define STRING_HYDROGEN_FLUORIDE_HF "HF"
#define STRING_PHOSPHORUS_PENTAFLUORIDE_PF5 "PF5"
#define STRING_PHOSPORYL_FLUORIDE_POF3 "POF3"
#define STRING_CARBON_MONOXIDE_CO "CO"
#define STRING_CARBON_DIOXIDE_CO2 "CO2"

#define FXLS8974_INT_STATUS  "INT_STATUS"
#define TEMPERATURE_DEGC      "degC"
#define VECTOR_MAGNITUDE_UNIT "mG[VM]"
#define ACCEL_X_AXIS_UNIT     "mGX"
#define ACCEL_Y_AXIS_UNIT     "mGY"
#define ACCEL_Z_AXIS_UNIT     "mGZ"
#define FXLS8974_PROD_REV     "PROD_REV:"
#define FXLS8974_WHO_AM_I     "WHO_AM_I:"
#define FXLS8974_ORIENT_STATUS "ORIENT_ST:"
#define PRINT_SPACE_CHAR            " "
#define SBDT_RESERVED         "SBDT_RESERVED"
#define SBDT_INVALID          "SBDT_INVALID"

#define COMBO_4DOF_COUNT  "4DOF_COUNTS:"
#define COMBO_DOF_DEVSTAT0  "4DOF_DEVSTAT0:"
#define COMBO_DOF_DEVSTAT1  "4DOF_DEVSTAT1:"
#define COMBO_DOF_DEVSTAT2  "4DOF_DEVSTAT2:"
#define COMBO_DOF_DEVSTAT3  "4DOF_DEVSTAT3:"
#define COMBO_TEMPERATURE   "degC:"
#define COMBO_GYRO_X_UNIT     "DPS[X]"
#define COMBO_GYRO_Y_UNIT     "DPS[Y]"
#define COMBO_GYRO_Z_UNIT     "DPS[Z]"
#define COMBO_ACCEL_X_UNIT    "mGX"
#define COMBO_ACCEL_Y_UNIT    "mGY"
#define COMBO_ACCEL_Z_UNIT    "mGZ"
#define T25 23040U
#define TSENSE 256U
#define ROOM 25U

#define COMBO_6DOF_COUNT  "6DOF_COUNTS:"
#define COMBO_6DOF_DEVSTAT_SUM "6DOF_DEVSTAT_SUM:"
#define COMBO_6DOF_DEVSTAT_DET "6DOF_DEVSTAT_DET:"
#define COMBO_6DOF_ACC01STAT "6DOF_ACC01STAT:"
#define COMBO_6DOF_ACC2ARC0STAT "6DOF_ACC2ARC0STAT:"
#define COMBO_6DOF_ARC12STAT "6DOF_ARC12STAT:"

#define NMH1000_STATUS "NMH1000_STATUS:"
#define NMH1000_PIN_HIGH  "PIN_HIGH"
#define NMH1000_PIN_LOW   "PIN_LOW"
#define NMH1000_MAGNETIC_UNIT "Gauss"   //Gauss
#define NMH1000_MAGNETIC_WHO_AM_I "MAG_WHO_AM_I:"

#define MPL3115_ABS_PRESSURE_UNIT    "Pa"
#define MPL3115_ABS_PRESSURE_DELTA_UNIT    "Pa(D)"
#define MPL3115_ABS_ALTITUDE_UNIT    "Meters"
#define MPL3115_ABS_ALTITUDE_DELTA_UNIT    "Meters(D)"
#define MPL3115_ABS_TEMPERATURE_UNIT    "degC"
#define MPL3115_ABS_TEMPERATURE_DELTA_UNIT    "degC(D)"
#define MPL3115_WHO_AM_I "P_WHO_AM_I:"
#define MPL3115_INT_SOURCE "INT_SOURCE:"

#define IN100_VCC_UNIT "V"
#define IN100_COUNT  "IN100_COUNTS:"
#define IN100_GPIO_STATUS  "GPIO STATUS"
#define IN100_GPIO_EDGES   "GPIO EDGES"
#define IN100_ADC_CH0   "ADC_CH0"
#define IN100_ADC_CH1   "ADC_CH1"
#define IN100_ADC_CH2   "ADC_CH2"
#define IN100_ADC_CH3   "ADC_CH3"
#define IN100_TIME_STAMP_0 "ALIVE SEC"
#define IN100_TIME_STAMP_1 "ALIVE TIME"
#define IN100_ADV_COUNT "ADV EVENTS"
#define IN100_CUSTOMER_PRODUCT_ID "PRODUCT ID"
#define IN100_BLUETOOTH_DEVICE_ADDRESS "BLE DEV ADDRESS"

#define NTM_UUID "NTM_UUID"
#define NTM_DERIVATIVE_PART_NUMBER "NTM DERIVATIVE PART NUMBER"
#define NTM_FIRMWARE_VERSION "NTM FIRMWARE VERSION"
#define NTM_HARDWARE_VERSION "NTM HARDWARE VERSION"
#define NTM_TIRE_LOCATION_FRONT_LEFT "FRONT LEFT"
#define NTM_TIRE_LOCATION_FRONT_RIGHT "FRONT RIGHT"
#define NTM_TIRE_LOCATION_REAR_RIGHT "REAR RIGHT"
#define NTM_TIRE_LOCATION_REAR_LEFT "REAR LEFT"
#define NTM_TIRE_LOCATION_UNDEFINED "UNDEF LOC"
#define NTM_PRESSURE_KPA_UNIT "kPa"
#define NTM_PRESSURE_PSI_UNIT "PSI"
#define NTM_ADC_UNIT "[LSB] ADC"
#define NTM_ADC_VREF "[V] ADC VREF"
#define NTM_VOLTAGE_COMP "V"
#define NTM_TEMPERATURE_COMP "degC"
#define NTM_ACCEL_X_AXIS_UNIT "GX"  //not mG
#define NTM_ACCEL_Z_AXIS_UNIT "GZ"  //not mG
#define NTM_SYSTEM_FAULT_MSG "NTM SYSTEM FAULT"
#define NTM_SYSTEM_FAULT_HISTORY_MSG  "NTM SYSTEM FAULT HISTORY"
#define NTM_ROTATION_PERIOD "ROTATION PERIOD [mS]"
#define NTM_ROTATION_CW_MSG "CLOCKWISE ROTATION"
#define NTM_ROTATION_CCW_MSG "COUNTER CLOCKWISE ROTATION"
#define NTM_ROTATION_COUNT_ROLLOVER_MSG "NTM ROTATION COUNT ROLLOVER HAS OCCURRED"
#define NTM_ROTATION_COUNTS_MSG "NTM ROTATION COUNTS"
#define NTM_CONTACT_PATCH_mS "NTM CONTACT PATCH DURATION [mS]"
#define NTM_CONTACT_PATCH_DEGREES "NTM CONTACT PATH LENGTH [Degrees of Rotation]"
#define NTM_TREAD_DEPTH "NTM TREAD DEPTH [mm]"
#define NTM_TIRE_LOAD "NTM TIRE LOAD [kg]"
#define NTM_SLIP_ANGLE "NTM SLIP ANGLE [Degrees of Rotation]"
#define NTM_RAPID_DECOMPRESSION_MSG "NTM RAPID DECOMPRESSION DETECTED"
#define NTM_SHOCK_DETECTED_IN_X_MSG "NTM LATERAL SHOCK DETECTED"
#define NTM_SHOCK_DETECTED_IN_Z_MSG "NTM RADIAL SHOCK DETECTED"
#define NTM_DELAMINATION_WARNING_MSG "NTM DELAMINATION WARNING"

#define RELFASH_ACK_ENTER_BOOT_MODE "NA"
#define RELFASH_ACK_VERIFY_COMMUNICATION "NA"
#define REFLASH_ACK_READ_MEMORY "NA"
#define REFLASH_ACK_ERASE_MEMORY "NA"
#define REFLASH_ACK_PROGRAM_MEMERY "NA"
#define REFLASH_ACK_RETURN_TO_APP_MODE "NA"

#define NBP_UUID "NBP UUID"
#define NBP_DERIVATIVE_PART_NUMBER "NBP DER PN"
#define NBP_FIRMWARE_VERSION "NBP FWVER"
#define NBP_HARDWARE_VERSION "NBP HWVER"
#define NBP_STATUS "NBP LAST STATUS"
#define NBP_SENSTATUS "NBP STATUS"
#define NBP_VOLTAGE_COMP "V"
#define NBP_PRESSURE_kPa_COMP "kPa"
#define NBP_TEMPERATURE_COMP "degC"
#define NBP_PRESSURE_kPa_AVERAGE "kPa"
#define NBP_TEMPERATURE_AVERAGE "degC"
#define NBP_PRESSURE_CHANGE_RATE "kPa/s"
#define NBP_TEMPERATURE_CHANGE_RATE "degC/s"
#define NBP_ACCELERATION_X "mGX"
#define NBP_ACCELERATION_Z "mGZ"
#define NBP_VENT_OPEN_MSG "NBP VENT OPEN DETECTED"
#define NBP_VENT_OPEN_HISTORY_MSG "NBP VENT OPEN HISTORY"

#define PAGE_1_PREFIX "SBDT_PAGE1"
#define PAGE_2_PREFIX "SBDT_PAGE2"
#define PAGE_3_PREFIX "SBDT_PAGE3"
#define PAGE_4_PREFIX "SBDT_PAGE4"


//enum of data types used by sbdt (format)
typedef enum {
    uint8bit = 0,
    int8bit,
    uint16bit,
    int16bit,
    uint32bit,
    int32bit,
    hex,
    text,
    other
} sbdt_format_t;


typedef struct {
    uint8_t ID;
    char name[40];   //column D
    uint8_t bytes_to_read;   //column E
    sbdt_format_t format;   //column F
    char post_fix_string[40];  //column G
    uint8_t sbdt_algo;        //To be used on the data computation session
} sbdt_def_t;


void string_numeric_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void generic_numeric_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void lowg_3axis_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void combo_4dof_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void combo_6dof_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void nmh1000_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void mpl3115_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void in100_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void ntm88_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void ntm88_reflash_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void nbp8_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void paging_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);
void intToBinary(uint32_t num, char* str, uint8_t bits);
int32_t twos_complement(uint32_t value, uint8_t bit_width);


#endif /* SBDT_ALGO_H_ */
