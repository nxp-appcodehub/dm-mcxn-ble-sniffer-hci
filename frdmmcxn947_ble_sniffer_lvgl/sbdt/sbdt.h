/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef SBDT_H_
#define SBDT_H_


#include "sbdt_algo.h"

#define BLE_PAYLOAD_SIZE 31
#define BLE_DEV_NAME_ID 0x09
#define BLE_TX_POWER_LEVEL_ID 0x0A
#define BLE_MFR_DATA_ID 0xFF
#define BLE_MFR_HEADER 4U
#define NXP_SENSOR_SBDT_V1        1U

 // Max Advertisement Data Length
#define MAX_ADV_DATA_LENGTH      31
#define LE_REPORT_NUMBER_MAX     25
#define SBDT_PER_REPORT_MAX       8U
#define SBDT_STRING_CHAR_MAX     50U
#define TIMEOUT_THRESHOLD_MS  15000


typedef enum {
    str,
    numeric,
    lowg_3axis,
    combo_4dof,
    combo_6dof,
    mag,
    pressure,
    beacon,
    tpms,
    tpms_reflash,
    bpms,
    paging,
    reserved
} sbdt_algo_types_t;


typedef struct {
    char data[SBDT_STRING_CHAR_MAX];
    uint8_t id;
} sbdt_data_t;


typedef struct {
    uint8_t beacon_name_len;
    char beacon_name[30];
    uint8_t mfr_data_len;
    uint16_t mfr_id;
    uint8_t mfr_data[30];
    uint8_t payload_ver;  /* by default = 1 */
    uint8_t beacon_TX_Power;
    bool TX_Power;
    bool mfr_data_detected;
    bool NXP_SBDT_Sensor;
    sbdt_data_t sbdt[SBDT_PER_REPORT_MAX];
    uint8_t sbdt_qty;
}ble_payload_t;



typedef enum {
    NO_ERRORS = 0,
    SUCESS = 0,
    NOT_HCI_LE_ADV_REPORT = 1,
    NOT_DEFINED
} BLE_Sniffer_err_t;



// HCI LE Advertising Report Structure
typedef struct {
    uint8_t event_type;
    uint8_t address_type;
    uint8_t bd_addr[6];
    uint8_t data_length;
    uint8_t data[MAX_ADV_DATA_LENGTH];
    ble_payload_t ADV_Data;
    int8_t rssi;
} HCI_LE_Advertising_Report;



// HCI LE Advertising Structure
typedef struct {
    uint8_t sync;
    uint8_t event_code;
    uint8_t param_length;
    uint8_t subevent_code;
    uint8_t num_reports;
    HCI_LE_Advertising_Report adv_report[LE_REPORT_NUMBER_MAX];
    BLE_Sniffer_err_t err_code;
} HCI_LE_Frame_t;



/* Fixed Text String - SBDT. */
extern const sbdt_def_t sbdt_00_reserved; 
extern const sbdt_def_t sbdt_01_UTF8_string; 
extern const sbdt_def_t sbdt_02_Fixed_STATUS; 
extern const sbdt_def_t sbdt_03_Fixed_WARNING; 
extern const sbdt_def_t sbdt_04_Fixed_CRITICAL; 
extern const sbdt_def_t sbdt_05_Fixed_TEMPERATURE;
extern const sbdt_def_t sbdt_06_Fixed_RECHARGE;
extern const sbdt_def_t sbdt_07_Fixed_BATTERY; 
extern const sbdt_def_t sbdt_08_Fixed_VOLTAGE; 
extern const sbdt_def_t sbdt_09_Fixed_LOW;
extern const sbdt_def_t sbdt_0A_Fixed_HIGH;
extern const sbdt_def_t sbdt_0B_Fixed_Volts;
extern const sbdt_def_t sbdt_0C_Fixed_Amps;
extern const sbdt_def_t sbdt_0D_Fixed_Seconds;
extern const sbdt_def_t sbdt_0E_Fixed_Watts;
extern const sbdt_def_t sbdt_0F_Fixed_dBm;
extern const sbdt_def_t sbdt_10_Fixed_dBA_SPL;
extern const sbdt_def_t sbdt_11_Fixed_DEGREE_OFF_OF_VERTICAL;
extern const sbdt_def_t sbdt_12_Fixed_DEGREE_OFF_OF_HORIZONTAL;
extern const sbdt_def_t sbdt_13_Fixed_GPS_COORDINATES;
extern const sbdt_def_t sbdt_14_Fixed_Lux;
extern const sbdt_def_t sbdt_15_Fixed_Candela;
extern const sbdt_def_t sbdt_16_Fixed_Gauss;
extern const sbdt_def_t sbdt_17_Fixed_Tesla;
extern const sbdt_def_t sbdt_18_Fixed_PSI;
extern const sbdt_def_t sbdt_19_Fixed_Pascal;
extern const sbdt_def_t sbdt_1A_Fixed_Meters;
extern const sbdt_def_t sbdt_1B_Fixed_Meters_per_second;
extern const sbdt_def_t sbdt_1C_Fixed_Meters_per_second_2;
extern const sbdt_def_t sbdt_1D_Fixed_grams;
extern const sbdt_def_t sbdt_1E_Fixed_mg;
extern const sbdt_def_t sbdt_1F_Fixed_Newton;
extern const sbdt_def_t sbdt_20_Fixed_Kilogram;
extern const sbdt_def_t sbdt_21_Fixed_Acceleration_Events;
extern const sbdt_def_t sbdt_22_Fixed_Temperature_Events;
extern const sbdt_def_t sbdt_23_Fixed_Rate_Events;
extern const sbdt_def_t sbdt_24_Fixed_Pressure_Events;
extern const sbdt_def_t sbdt_25_Fixed_Altitude_Events;
extern const sbdt_def_t sbdt_26_Fixed_Magnetic_Events;
extern const sbdt_def_t sbdt_27_Fixed_PPM;
extern const sbdt_def_t sbdt_28_Fixed_HF;
extern const sbdt_def_t sbdt_29_Fixed_PF5;
extern const sbdt_def_t sbdt_2A_Fixed_POF3;
extern const sbdt_def_t sbdt_2B_Fixed_CO;
extern const sbdt_def_t sbdt_2C_CO2;
extern const sbdt_def_t sbdt_2D_reserved;
extern const sbdt_def_t sbdt_2E_reserved;
extern const sbdt_def_t sbdt_2F_reserved;
extern const sbdt_def_t sbdt_30_reserved;
extern const sbdt_def_t sbdt_31_reserved;
extern const sbdt_def_t sbdt_32_reserved;
extern const sbdt_def_t sbdt_33_reserved;
extern const sbdt_def_t sbdt_34_reserved;

/* Common Numerica data format - SBDT. */
extern const sbdt_def_t sbdt_35_Common_Numeric;
extern const sbdt_def_t sbdt_36_Common_Numeric;
extern const sbdt_def_t sbdt_37_Common_Numeric;
extern const sbdt_def_t sbdt_38_Common_Numeric;
extern const sbdt_def_t sbdt_39_reserved;
extern const sbdt_def_t sbdt_3A_reserved;
extern const sbdt_def_t sbdt_3B_reserved;
extern const sbdt_def_t sbdt_3C_reserved;

/* FXLS894 - Accelerometer 3-axis Family (lowg) - SBDT. */
extern const sbdt_def_t sbdt_3D_FXLS8974_INT_STATUS;
extern const sbdt_def_t sbdt_3E_FXLS8974_TEMP_OUT;
extern const sbdt_def_t sbdt_3F_FXLS8974_VECM_2g;
extern const sbdt_def_t sbdt_40_FXLS8974_XYZ_2g;
extern const sbdt_def_t sbdt_41_FXLS8974_X_2g;
extern const sbdt_def_t sbdt_42_FXLS8974_Y_2g;
extern const sbdt_def_t sbdt_43_FXLS8974_Z_2g;
extern const sbdt_def_t sbdt_44_FXLS8974_VECM_4g;
extern const sbdt_def_t sbdt_45_FXLS8974_XYZ_4g;
extern const sbdt_def_t sbdt_46_FXLS8974_X_4g;
extern const sbdt_def_t sbdt_47_FXLS8974_Y_4g;
extern const sbdt_def_t sbdt_48_FXLS8974_Z_4g;
extern const sbdt_def_t sbdt_49_FXLS8974_VECM_8g;
extern const sbdt_def_t sbdt_4A_FXLS8974_XYZ_8g;
extern const sbdt_def_t sbdt_4B_FXLS8974_X_8g;
extern const sbdt_def_t sbdt_4C_FXLS8974_Y_8g;
extern const sbdt_def_t sbdt_4D_FXLS8974_Z_8g;
extern const sbdt_def_t sbdt_4E_FXLS8974_VECM_16g;
extern const sbdt_def_t sbdt_4F_FXLS8974_XYZ_16g;
extern const sbdt_def_t sbdt_50_FXLS8974_X_16g;
extern const sbdt_def_t sbdt_51_FXLS8974_Y_16g;
extern const sbdt_def_t sbdt_52_FXLS8974_Z_16g;
extern const sbdt_def_t sbdt_53_FXLS8974_PROD_REV;
extern const sbdt_def_t sbdt_54_FXLS8974_WHO_AM_I;
extern const sbdt_def_t sbdt_55_FXLS8974_ORIENT_STATUS;
extern const sbdt_def_t sbdt_56_reserved;
extern const sbdt_def_t sbdt_57_reserved;
extern const sbdt_def_t sbdt_58_reserved;
extern const sbdt_def_t sbdt_59_reserved;

/* 4DOF Arches and Variants - SBDT. */
extern const sbdt_def_t sbdt_5A_4DOF_COUNT;
extern const sbdt_def_t sbdt_5B_4DOF_DEVSTAT0;
extern const sbdt_def_t sbdt_5C_4DOF_DEVSTAT1;
extern const sbdt_def_t sbdt_5D_4DOF_DEVSTAT2;
extern const sbdt_def_t sbdt_5E_4DOF_DEVSTAT3;
extern const sbdt_def_t sbdt_5F_4DOF_TEMPERATURE;
extern const sbdt_def_t sbdt_60_4DOF_GYRO_X_125DPS;
extern const sbdt_def_t sbdt_61_4DOF_GYRO_Y_125DPS;
extern const sbdt_def_t sbdt_62_4DOF_GYRO_Z_125DPS;
extern const sbdt_def_t sbdt_63_4DOF_GYRO_X_350DPS;
extern const sbdt_def_t sbdt_64_4DOF_GYRO_Y_350DPS;
extern const sbdt_def_t sbdt_65_4DOF_GYRO_Z_350DPS;
extern const sbdt_def_t sbdt_66_4DOF_ACCEL_X_1_5g;
extern const sbdt_def_t sbdt_67_4DOF_ACCEL_Y_1_5g;
extern const sbdt_def_t sbdt_68_4DOF_ACCEL_Z_1_5g;
extern const sbdt_def_t sbdt_69_4DOF_ACCEL_X_24g;
extern const sbdt_def_t sbdt_6A_4DOF_ACCEL_Y_24g;
extern const sbdt_def_t sbdt_6B_4DOF_ACCEL_Z_24g;
extern const sbdt_def_t sbdt_6C_reserved;
extern const sbdt_def_t sbdt_6D_reserved;
extern const sbdt_def_t sbdt_6E_reserved;
extern const sbdt_def_t sbdt_6F_reserved;

/* 6DOF Zion and Variants - SBDT. */
extern const sbdt_def_t sbdt_70_6DOF_COUNT;
extern const sbdt_def_t sbdt_71_6DOF_DEVSTAT_SUM;
extern const sbdt_def_t sbdt_72_6DOF_DEVSTAT_DET;
extern const sbdt_def_t sbdt_73_6DOF_ACC01STAT;
extern const sbdt_def_t sbdt_74_6DOF_ACC2ARC0STAT;
extern const sbdt_def_t sbdt_75_6DOF_ARC12STAT;
extern const sbdt_def_t sbdt_76_6DOF_TEMPERATURE;
extern const sbdt_def_t sbdt_77_6DOF_GYRO_X_125DPS;
extern const sbdt_def_t sbdt_78_6DOF_GYRO_Y_125DPS;
extern const sbdt_def_t sbdt_79_6DOF_GYRO_Z_125DPS;
extern const sbdt_def_t sbdt_7A_6DOF_GYRO_X_350DPS;
extern const sbdt_def_t sbdt_7B_6DOF_GYRO_Y_350DPS;
extern const sbdt_def_t sbdt_7C_6DOF_GYRO_Z_350DPS;
extern const sbdt_def_t sbdt_7D_6DOF_ACCEL_X_1_5g;
extern const sbdt_def_t sbdt_7E_6DOF_ACCEL_Y_1_5g;
extern const sbdt_def_t sbdt_7F_6DOF_ACCEL_Z_1_5g;
extern const sbdt_def_t sbdt_80_6DOF_ACCEL_X_6g;
extern const sbdt_def_t sbdt_81_6DOF_ACCEL_Y_6g;
extern const sbdt_def_t sbdt_82_6DOF_ACCEL_Z_6g;
extern const sbdt_def_t sbdt_83_reserved;
extern const sbdt_def_t sbdt_84_reserved;
extern const sbdt_def_t sbdt_85_reserved;

/* Magnetometer Ayomani - SBDT. */
extern const sbdt_def_t sbdt_86_NMH1000_STATUS;
extern const sbdt_def_t sbdt_87_NMH1000_OUT_M_REG;
extern const sbdt_def_t sbdt_88_NMH1000_WHO_AM_I;
extern const sbdt_def_t sbdt_89_reserved;
extern const sbdt_def_t sbdt_8A_reserved;
extern const sbdt_def_t sbdt_8B_reserved;
extern const sbdt_def_t sbdt_8C_reserved;

/* FXPQ3115BVS Horizon and Family (Altimeter Pressure) - SBDT. */
extern const sbdt_def_t sbdt_8D_FXPQ3115_STATUS;
extern const sbdt_def_t sbdt_8E_FXPQ3115_PRESSURE;
extern const sbdt_def_t sbdt_8F_FXPQ3115_PRESSURE_DELTA;
extern const sbdt_def_t sbdt_90_FXPQ3115_ALTITUDE;
extern const sbdt_def_t sbdt_91_FXPQ3115_ALTITUDE_DELTA;
extern const sbdt_def_t sbdt_92_FXPQ3115_TEMPERATURE;
extern const sbdt_def_t sbdt_93_FXPQ3115_TEMPERATURE_DELTA;
extern const sbdt_def_t sbdt_94_FXPQ3115_WHO_AM_I;
extern const sbdt_def_t sbdt_95_FXPQ3115_INT_SOURCE;
extern const sbdt_def_t sbdt_96_reserved;
extern const sbdt_def_t sbdt_97_reserved;
extern const sbdt_def_t sbdt_98_reserved;
extern const sbdt_def_t sbdt_99_reserved;

/* IN100 - BLE Beacon - SBDT. */
extern const sbdt_def_t sbdt_9A_IN100_VCC;
extern const sbdt_def_t sbdt_9B_IN100_TEMPERATURE;
extern const sbdt_def_t sbdt_9C_IN100_1WIRE_COUNT;
extern const sbdt_def_t sbdt_9D_IN100_GPIO_STATUS;
extern const sbdt_def_t sbdt_9E_IN100_GPIO_EDGE_COUNT;
extern const sbdt_def_t sbdt_9F_IN100_ADC_CH0;
extern const sbdt_def_t sbdt_A0_IN100_ADC_CH1;
extern const sbdt_def_t sbdt_A1_IN100_ADC_CH2;
extern const sbdt_def_t sbdt_A2_IN100_ADC_CH3;
extern const sbdt_def_t sbdt_A3_IN100_TIME_STAMP_0;
extern const sbdt_def_t sbdt_A4_IN100_TIME_STAMP_1;
extern const sbdt_def_t sbdt_A5_IN100_ADV_COUNT;
extern const sbdt_def_t sbdt_A6_IN100_CUSTOMER_PRODUCT_ID;
extern const sbdt_def_t sbdt_A7_IN100_BLUETOOTH_DEVICE_ADDRESS;
extern const sbdt_def_t sbdt_A8_reserved;
extern const sbdt_def_t sbdt_A9_reserved;
extern const sbdt_def_t sbdt_AA_reserved;
extern const sbdt_def_t sbdt_AB_reserved;

/* NTM - TPMS Sensor - SBDT. */
extern const sbdt_def_t sbdt_AC_NTM_UUID;
extern const sbdt_def_t sbdt_AD_NTM_DERIVATIVE_PN;
extern const sbdt_def_t sbdt_AE_NTM_FW_VER;
extern const sbdt_def_t sbdt_AF_NTM_HW_VER;
extern const sbdt_def_t sbdt_B0_NTM_TIRE_LOCATION;
extern const sbdt_def_t sbdt_B1_NTM_Pressure_kPa_COMP;
extern const sbdt_def_t sbdt_B2_NTM_Pressure_PSI;
extern const sbdt_def_t sbdt_B3_NTM_AD3;
extern const sbdt_def_t sbdt_B4_NTM_AD4;
extern const sbdt_def_t sbdt_B5_NTM_ADC_VREF;
extern const sbdt_def_t sbdt_B6_NTM_VOLTAGE_COMP;
extern const sbdt_def_t sbdt_B7_NTM_TEMPERATURE_COMP;
extern const sbdt_def_t sbdt_B8_NTM_X;
extern const sbdt_def_t sbdt_B9_NTM_X_90g;
extern const sbdt_def_t sbdt_BA_NTM_X_400g;
extern const sbdt_def_t sbdt_BB_NTM_X_520g;
extern const sbdt_def_t sbdt_BC_NTM_X_400g_r2;
extern const sbdt_def_t sbdt_BD_NTM_Z;
extern const sbdt_def_t sbdt_BE_NTM_Z_90g;
extern const sbdt_def_t sbdt_BF_NTM_Z_400g;
extern const sbdt_def_t sbdt_C0_NTM_Z_550g;
extern const sbdt_def_t sbdt_C1_NTM_SYSTEM_FAULT_MSG;
extern const sbdt_def_t sbdt_C2_NTM_SYSTEM_FAULT_HISTORY_MSG;
extern const sbdt_def_t sbdt_C3_NTM_ROTATION_PERIOD;
extern const sbdt_def_t sbdt_C4_NTM_ROTATION_CW_MSG;
extern const sbdt_def_t sbdt_C5_NTM_ROTATION_CCW_MSG;
extern const sbdt_def_t sbdt_C6_NTM_ROTATION_COUNT_ROLLOVER_MSG;
extern const sbdt_def_t sbdt_C7_NTM_ROTATION_COUNTS_MSG;
extern const sbdt_def_t sbdt_C8_NTM_CONTACT_PATCH_mS;
extern const sbdt_def_t sbdt_C9_NTM_CONTACT_PATCH_DEG;
extern const sbdt_def_t sbdt_CA_NTM_TREAD_DEPTH;
extern const sbdt_def_t sbdt_CB_NTM_TIRE_LOAD;
extern const sbdt_def_t sbdt_CC_NTM_SLIP_ANGLE;
extern const sbdt_def_t sbdt_CD_NTM_RAPID_DECOMPRESSION_MSG;
extern const sbdt_def_t sbdt_CE_NTM_SHOCK_DETECTED_IN_X_MSG;
extern const sbdt_def_t sbdt_CF_NTM_SHOCK_DETECTED_IN_Z_MSG;
extern const sbdt_def_t sbdt_D0_NTM_DELAMINATION_WARNING_MSG;
extern const sbdt_def_t sbdt_D1_reserved;
extern const sbdt_def_t sbdt_D2_reserved;
extern const sbdt_def_t sbdt_D3_reserved;
extern const sbdt_def_t sbdt_D4_reserved;
extern const sbdt_def_t sbdt_D5_reserved;

/* REFLASH Acknowledge shared by NTM & NBP - SBDT. */
extern const sbdt_def_t sbdt_D6_RELFASH_ACK_ENTER_BOOT_MODE;
extern const sbdt_def_t sbdt_D7_RELFASH_ACK_VERIFY_COMMUNICATION;
extern const sbdt_def_t sbdt_D8_REFLASH_ACK_READ_MEMORY;
extern const sbdt_def_t sbdt_D9_REFLASH_ACK_ERASE_MEMORY;
extern const sbdt_def_t sbdt_DA_REFLASH_ACK_PROGRAM_MEMERY;
extern const sbdt_def_t sbdt_DB_REFLASH_ACK_RETURN_TO_APP_MODE;
extern const sbdt_def_t sbdt_DC_reserved;
extern const sbdt_def_t sbdt_DD_reserved;
extern const sbdt_def_t sbdt_DE_reserved;
extern const sbdt_def_t sbdt_DF_reserved;

/* NBP Battery Pressure Monitor System - SBDT. */
extern const sbdt_def_t sbdt_E0_NBP_UUID;
extern const sbdt_def_t sbdt_E1_NBP_DERIVATIVE_PN;
extern const sbdt_def_t sbdt_E2_NBP_FW_VER;
extern const sbdt_def_t sbdt_E3_NBP_HW_VER;
extern const sbdt_def_t sbdt_E4_NBP_STATUS;
extern const sbdt_def_t sbdt_E5_NBP_SENSTATUS;
extern const sbdt_def_t sbdt_E6_NBP_VOLTAGE_COMP;
extern const sbdt_def_t sbdt_E7_NBP_PRESSURE_kPa_COMP;
extern const sbdt_def_t sbdt_E8_NBP_TEMPERATURE_COMP;
extern const sbdt_def_t sbdt_E9_NBP_PRESSURE_kPa_AVERAGE;
extern const sbdt_def_t sbdt_EA_NBP_TEMPERATURE_AVERAGE;
extern const sbdt_def_t sbdt_EB_NBP_PRESSURE_CHANGE_RATE;
extern const sbdt_def_t sbdt_EC_NBP_TEMP_CHANGE_RATE;
extern const sbdt_def_t sbdt_ED_NBP_ACCEL_X;
extern const sbdt_def_t sbdt_EE_NBP_ACCEL_Z;
extern const sbdt_def_t sbdt_EF_NBP_VENT_OPEN_MSG;
extern const sbdt_def_t sbdt_F0_NBP_VENT_OPEN_HISTORY_MSG;
extern const sbdt_def_t sbdt_F1_reserved;
extern const sbdt_def_t sbdt_F2_reserved;
extern const sbdt_def_t sbdt_F3_reserved;
extern const sbdt_def_t sbdt_F4_reserved;
extern const sbdt_def_t sbdt_F5_reserved;
extern const sbdt_def_t sbdt_F6_reserved;
extern const sbdt_def_t sbdt_F7_reserved;
extern const sbdt_def_t sbdt_F8_reserved;
extern const sbdt_def_t sbdt_F9_reserved;
extern const sbdt_def_t sbdt_FA_reserved;

/* PAGING definitions - SBDT. */
extern const sbdt_def_t sbdt_FB_Page_1_Prefix;
extern const sbdt_def_t sbdt_FC_Page_2_Prefix;
extern const sbdt_def_t sbdt_FD_Page_3_Prefix;
extern const sbdt_def_t sbdt_FE_Page_4_Prefix;
extern const sbdt_def_t sbdt_FF_SBDT_INVALID;

/* END OF SBDT DEFINITIONS */

uint8_t decode_mfr_data(HCI_LE_Advertising_Report* report, ble_payload_t* decoded, char* final_str);
bool decode_sbdt(uint8_t* data, char* decoded, sbdt_def_t sbdt_def);


#endif /* SBDT_H_ */


