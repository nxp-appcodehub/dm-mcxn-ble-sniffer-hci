/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "sbdt.h"


/* Fixed Text String - SBDT. */
const sbdt_def_t sbdt_00_reserved = { 0, "",0, other, "", str };
const sbdt_def_t sbdt_01_UTF8_string = { 0x01, "UTF8_String", 0xFF, text, "", str };  /* Length Varies, read bytes until ETX */
const sbdt_def_t sbdt_02_Fixed_STATUS = { 0x02, "Fixed_text_string", 0, text, "*STATUS*", str };
const sbdt_def_t sbdt_03_Fixed_WARNING = { 0x03, "Fixed_text_string", 0, text, "*WARNING*", str };
const sbdt_def_t sbdt_04_Fixed_CRITICAL = { 0x04, "Fixed_text_string", 0, text, "*CRITICAL*", str };
const sbdt_def_t sbdt_05_Fixed_TEMPERATURE = { 0x05, "Fixed_text_string", 0, text, "TEMPERATURE", str };
const sbdt_def_t sbdt_06_Fixed_RECHARGE = { 0x06, "Fixed_text_string", 0, text, "RE-CHARGE", str };
const sbdt_def_t sbdt_07_Fixed_BATTERY = { 0x07, "Fixed_text_string", 0, text, "BATTERY", str };
const sbdt_def_t sbdt_08_Fixed_VOLTAGE = { 0x08, "Fixed_text_string", 0, text, "VOLTAGE", str };
const sbdt_def_t sbdt_09_Fixed_LOW = { 0x09, "Fixed_text_string", 0, text, "LOW", str };
const sbdt_def_t sbdt_0A_Fixed_HIGH = { 0x0A, "Fixed_text_string", 0, text, "HIGH", str };
const sbdt_def_t sbdt_0B_Fixed_Volts = { 0x0B, "Fixed_text_string", 0, text, "Volts", str };
const sbdt_def_t sbdt_0C_Fixed_Amps = { 0x0C, "Fixed_text_string", 0, text, "Amps", str };
const sbdt_def_t sbdt_0D_Fixed_Seconds = { 0x0D, "Fixed_text_string", 0, text, "Seconds", str };
const sbdt_def_t sbdt_0E_Fixed_Watts = { 0x0E, "Fixed_text_string", 0, text, "Watts", str };
const sbdt_def_t sbdt_0F_Fixed_dBm = { 0x0F, "Fixed_text_string", 0, text, "dBm", str };
const sbdt_def_t sbdt_10_Fixed_dBA_SPL = { 0x10, "Fixed_text_string", 0, text, "dBA (SPL)", str };
const sbdt_def_t sbdt_11_Fixed_DEGREE_OFF_OF_VERTICAL = { 0x11, "Fixed_text_string", 0, text, "�DEG off of Vertical", str };
const sbdt_def_t sbdt_12_Fixed_DEGREE_OFF_OF_HORIZONTAL = { 0x12, "Fixed_text_string", 0, text, "�DEG off of Horizontal", str };
const sbdt_def_t sbdt_13_Fixed_GPS_COORDINATES = { 0x13, "Fixed_text_string", 0, text, "GPS Coordinates", str };
const sbdt_def_t sbdt_14_Fixed_Lux = { 0x14, "Fixed_text_string", 0, text, "Lux", str };
const sbdt_def_t sbdt_15_Fixed_Candela = { 0x15, "Fixed_text_string", 0, text, "Candela", str };
const sbdt_def_t sbdt_16_Fixed_Gauss = { 0x16, "Fixed_text_string", 0, text, "Gauss", str };
const sbdt_def_t sbdt_17_Fixed_Tesla = { 0x17, "Fixed_text_string", 0, text, "Tesla", str };
const sbdt_def_t sbdt_18_Fixed_PSI = { 0x18, "Fixed_text_string", 0, text, "PSI", str };
const sbdt_def_t sbdt_19_Fixed_Pascal = { 0x19, "Fixed_text_string", 0, text, "Pascal", str };
const sbdt_def_t sbdt_1A_Fixed_Meters = { 0x1A, "Fixed_text_string", 0, text, "Meters", str };
const sbdt_def_t sbdt_1B_Fixed_Meters_per_second = { 0x1B, "Fixed_text_string", 0, text, "Meters/second", str };
const sbdt_def_t sbdt_1C_Fixed_Meters_per_second_2 = { 0x1C, "Fixed_text_string", 0, text, "Meters/second^2", str };
const sbdt_def_t sbdt_1D_Fixed_grams = { 0x1D, "Fixed_text_string", 0, text, "grams", str };
const sbdt_def_t sbdt_1E_Fixed_mg = { 0x1E, "Fixed_text_string", 0, text, "mg", str };
const sbdt_def_t sbdt_1F_Fixed_Newton = { 0x1F, "Fixed_text_string", 0, text, "Newton", str };
const sbdt_def_t sbdt_20_Fixed_Kilogram = { 0x20, "Fixed_text_string", 0, text, "Kilogram", str };
const sbdt_def_t sbdt_21_Fixed_Acceleration_Events = { 0x21, "Fixed_text_string", 0, text, "Acceleration Events", str };
const sbdt_def_t sbdt_22_Fixed_Temperature_Events = { 0x22, "Fixed_text_string", 0, text, "Temperature Events", str };
const sbdt_def_t sbdt_23_Fixed_Rate_Events = { 0x23, "Fixed_text_string", 0, text, "Rate Events", str };
const sbdt_def_t sbdt_24_Fixed_Pressure_Events = { 0x24, "Fixed_text_string", 0, text, "Pressure Events", str };
const sbdt_def_t sbdt_25_Fixed_Altitude_Events = { 0x25, "Fixed_text_string", 0, text, "Altitude Events", str };
const sbdt_def_t sbdt_26_Fixed_Magnetic_Events = { 0x26, "Fixed_text_string", 0, text, "Magnetic Events", str };
const sbdt_def_t sbdt_27_Fixed_PPM = { 0x27, "Fixed_text_string", 0, text, "PPM", str };
const sbdt_def_t sbdt_28_Fixed_HF = { 0x28, "Fixed_text_string", 0, text, "Hyrogen Fluoride (HF)", str };
const sbdt_def_t sbdt_29_Fixed_PF5 = { 0x29, "Fixed_text_string", 0, text, "Phsophorus Pentafluoride (PF5)", str };
const sbdt_def_t sbdt_2A_Fixed_POF3 = { 0x2A, "Fixed_text_string", 0, text, "Phosphoryl Fluoride (POF3)", str };
const sbdt_def_t sbdt_2B_Fixed_CO = { 0x2B, "Fixed_text_string", 0, text, "Carbon Monoxide (CO)", str };
const sbdt_def_t sbdt_2C_CO2 = { 0x2C, "Fixed_text_string", 0, text, "Carbon Dioxide (CO2)", str };
const sbdt_def_t sbdt_2D_reserved = { 0x2D, "",0, other, "", reserved };
const sbdt_def_t sbdt_2E_reserved = { 0x2E, "",0, other, "", reserved };
const sbdt_def_t sbdt_2F_reserved = { 0x2F, "",0, other, "", reserved };
const sbdt_def_t sbdt_30_reserved = { 0x30, "",0, other, "", reserved };
const sbdt_def_t sbdt_31_reserved = { 0x31, "",0, other, "", reserved };
const sbdt_def_t sbdt_32_reserved = { 0x32, "",0, other, "", reserved };
const sbdt_def_t sbdt_33_reserved = { 0x33, "",0, other, "", reserved };
const sbdt_def_t sbdt_34_reserved = { 0x34, "",0, other, "", reserved };

/* Common Numerica data format - SBDT. */
const sbdt_def_t sbdt_35_Common_Numeric = { 0x35, "Common_Numeric", 1, uint8bit , "", numeric };
const sbdt_def_t sbdt_36_Common_Numeric = { 0x36, "Common_Numeric", 1, int8bit, "", numeric };
const sbdt_def_t sbdt_37_Common_Numeric = { 0x37, "Common_Numeric", 2, uint16bit, "", numeric };
const sbdt_def_t sbdt_38_Common_Numeric = { 0x38, "Common_Numeric", 2, int16bit, "", numeric };
const sbdt_def_t sbdt_39_reserved = { 0x39, "",0, other, "", reserved };
const sbdt_def_t sbdt_3A_reserved = { 0x3A, "",0, other, "", reserved };
const sbdt_def_t sbdt_3B_reserved = { 0x3B, "",0, other, "", reserved };
const sbdt_def_t sbdt_3C_reserved = { 0x3C, "",0, other, "", reserved };

/* FXLS894 - Accelerometer 3-axis Family (lowg) - SBDT. */
const sbdt_def_t sbdt_3D_FXLS8974_INT_STATUS = { 0x3D, "FXLS8974_INT_STATUS", 1, hex, "Low g Status", lowg_3axis };
const sbdt_def_t sbdt_3E_FXLS8974_TEMP_OUT = { 0x3E, "FXLS8974_TEMP_OUT", 1, hex, "�C", lowg_3axis };
const sbdt_def_t sbdt_3F_FXLS8974_VECM_2g = { 0x3F, "FXLS8974_VECM_2g", 2, hex, "g[vector_magnitude]", lowg_3axis };
const sbdt_def_t sbdt_40_FXLS8974_XYZ_2g = { 0x40, "FXLS8974_XYZ_2g", 6, hex, "(parse as per next 3)", lowg_3axis };
const sbdt_def_t sbdt_41_FXLS8974_X_2g = { 0x41, "FXLS8974_X_2g", 2, hex, "g[x] ", lowg_3axis };
const sbdt_def_t sbdt_42_FXLS8974_Y_2g = { 0x42, "FXLS8974_Y_2g", 2, hex, "g[y]", lowg_3axis };
const sbdt_def_t sbdt_43_FXLS8974_Z_2g = { 0x43, "FXLS8974_Z_2g", 2, hex, "g[z]", lowg_3axis };
const sbdt_def_t sbdt_44_FXLS8974_VECM_4g = { 0x44, "FXLS8974_VECM_4g", 2, hex, "g[vector_magnitude]", lowg_3axis };
const sbdt_def_t sbdt_45_FXLS8974_XYZ_4g = { 0x45, "FXLS8974_XYZ_4g", 6, hex, "(parse as per next 3)", lowg_3axis };
const sbdt_def_t sbdt_46_FXLS8974_X_4g = { 0x46, "FXLS8974_X_4g", 2, hex, "g[x] ", lowg_3axis };
const sbdt_def_t sbdt_47_FXLS8974_Y_4g = { 0x47, "FXLS8974_Y_4g", 2, hex, "g[y]", lowg_3axis };
const sbdt_def_t sbdt_48_FXLS8974_Z_4g = { 0x48, "FXLS8974_Z_4g", 2, hex, "g[z]", lowg_3axis };
const sbdt_def_t sbdt_49_FXLS8974_VECM_8g = { 0x49, "FXLS8974_VECM_8g", 2, hex, "g[vector_magnitude]", lowg_3axis };
const sbdt_def_t sbdt_4A_FXLS8974_XYZ_8g = { 0x4A, "FXLS8974_XYZ_8g", 6, hex, "(parse as per next 3)", lowg_3axis };
const sbdt_def_t sbdt_4B_FXLS8974_X_8g = { 0x4B, "FXLS8974_X_8g", 2, hex, "g[x] ", lowg_3axis };
const sbdt_def_t sbdt_4C_FXLS8974_Y_8g = { 0x4C, "FXLS8974_Y_8g", 2, hex, "g[y]", lowg_3axis };
const sbdt_def_t sbdt_4D_FXLS8974_Z_8g = { 0x4D, "FXLS8974_Z_8g", 2, hex, "g[z]", lowg_3axis };
const sbdt_def_t sbdt_4E_FXLS8974_VECM_16g = { 0x4E, "FXLS8974_VECM_16g", 2, hex, "g[vector_magnitude]", lowg_3axis };
const sbdt_def_t sbdt_4F_FXLS8974_XYZ_16g = { 0x4F, "FXLS8974_XYZ_16g", 6, hex, "(parse as per next 3)", lowg_3axis };
const sbdt_def_t sbdt_50_FXLS8974_X_16g = { 0x50, "FXLS8974_X_16g", 2, hex, "g[x] ", lowg_3axis };
const sbdt_def_t sbdt_51_FXLS8974_Y_16g = { 0x51, "FXLS8974_Y_16g", 2, hex, "g[y]", lowg_3axis };
const sbdt_def_t sbdt_52_FXLS8974_Z_16g = { 0x52, "FXLS8974_Z_16g", 2, hex, "g[z]", lowg_3axis };
const sbdt_def_t sbdt_53_FXLS8974_PROD_REV = { 0x53, "FXLS8974_PROD_REV", 1, hex, "Low g Product Revision", lowg_3axis };
const sbdt_def_t sbdt_54_FXLS8974_WHO_AM_I = { 0x54, "FXLS8974_WHO_AM_I", 1, hex, "Low g (part number)", lowg_3axis };
const sbdt_def_t sbdt_55_FXLS8974_ORIENT_STATUS = { 0x55, "FXLS8974_ORIENT_STATUS", 1, hex, "(& present decoded bit fields)", lowg_3axis };
const sbdt_def_t sbdt_56_reserved = { 0x56, "",0, other, "", reserved };
const sbdt_def_t sbdt_57_reserved = { 0x57, "",0, other, "", reserved };
const sbdt_def_t sbdt_58_reserved = { 0x58, "",0, other, "", reserved };
const sbdt_def_t sbdt_59_reserved = { 0x59, "",0, other, "", reserved };

/* 4DOF Arches and Variants - SBDT. */
const sbdt_def_t sbdt_5A_4DOF_COUNT = { 0x5A, "4DOF_COUNT", 1, hex, "4DOF Counts", combo_4dof, };
const sbdt_def_t sbdt_5B_4DOF_DEVSTAT0 = { 0x5B, "4DOF_DEVSTAT0", 1, hex, "4DOF DEVSTAT0", combo_4dof, };
const sbdt_def_t sbdt_5C_4DOF_DEVSTAT1 = { 0x5C, "4DOF_DEVSTAT1", 1, hex, "4DOF DEVSTAT1", combo_4dof, };
const sbdt_def_t sbdt_5D_4DOF_DEVSTAT2 = { 0x5D, "4DOF_DEVSTAT2", 1, hex, "4DOF DEVSTAT2", combo_4dof, };
const sbdt_def_t sbdt_5E_4DOF_DEVSTAT3 = { 0x5E, "4DOF_DEVSTAT3", 1, hex, "4DOF DEVSTAT3", combo_4dof, };
const sbdt_def_t sbdt_5F_4DOF_TEMPERATURE = { 0x5F, "4DOF_TEMPERATURE", 2, hex, "�C", combo_4dof, };
const sbdt_def_t sbdt_60_4DOF_GYRO_X_125DPS = { 0x60, "4DOF_GYRO_X_125DPS", 2, int16bit, "DPS[X]", combo_4dof, };
const sbdt_def_t sbdt_61_4DOF_GYRO_Y_125DPS = { 0x61, "4DOF_GYRO_Y_125DPS", 2, int16bit, "DPS[Y]", combo_4dof, };
const sbdt_def_t sbdt_62_4DOF_GYRO_Z_125DPS = { 0x62, "4DOF_GYRO_Z_125DPS", 2, int16bit, "DPS[Z]", combo_4dof, };
const sbdt_def_t sbdt_63_4DOF_GYRO_X_350DPS = { 0x63, "4DOF_GYRO_X_350DPS", 2, int16bit, "DPS[X]", combo_4dof, };
const sbdt_def_t sbdt_64_4DOF_GYRO_Y_350DPS = { 0x64, "4DOF_GYRO_Y_350DPS", 2, int16bit, "DPS[Y]", combo_4dof, };
const sbdt_def_t sbdt_65_4DOF_GYRO_Z_350DPS = { 0x65, "4DOF_GYRO_Z_350DPS", 2, int16bit, "DPS[Z]", combo_4dof, };
const sbdt_def_t sbdt_66_4DOF_ACCEL_X_1_5g = { 0x66, "4DOF_ACCEL_X_1.5g", 2, int16bit, "g[X]", combo_4dof, };
const sbdt_def_t sbdt_67_4DOF_ACCEL_Y_1_5g = { 0x67, "4DOF_ACCEL_Y_1.5g", 2, int16bit, "g[Y]", combo_4dof, };
const sbdt_def_t sbdt_68_4DOF_ACCEL_Z_1_5g = { 0x68, "4DOF_ACCEL_Z_1.5g", 2, int16bit, "g[Z]", combo_4dof, };
const sbdt_def_t sbdt_69_4DOF_ACCEL_X_24g = { 0x69, "4DOF_ACCEL_X_24.0g", 2, int16bit, "g[X]", combo_4dof, };
const sbdt_def_t sbdt_6A_4DOF_ACCEL_Y_24g = { 0x6A, "4DOF_ACCEL_Y_24.0g", 2, int16bit, "g[Y]", combo_4dof, };
const sbdt_def_t sbdt_6B_4DOF_ACCEL_Z_24g = { 0x6B, "4DOF_ACCEL_Z_24.0g", 2, int16bit, "g[Z]", combo_4dof, };
const sbdt_def_t sbdt_6C_reserved = { 0x6C, "",0, other, "", reserved };
const sbdt_def_t sbdt_6D_reserved = { 0x6D, "",0, other, "", reserved };
const sbdt_def_t sbdt_6E_reserved = { 0x6E, "",0, other, "", reserved };
const sbdt_def_t sbdt_6F_reserved = { 0x6F, "",0, other, "", reserved };

/* 6DOF Zion and Variants - SBDT. */
const sbdt_def_t sbdt_70_6DOF_COUNT = { 0x70, "6DOF_COUNT", 2, hex, "6DOF Counts", combo_6dof };
const sbdt_def_t sbdt_71_6DOF_DEVSTAT_SUM = { 0x71, "6DOF_DEVSTAT_SUM", 2, hex, "6DOF Device Status SUM", combo_6dof };
const sbdt_def_t sbdt_72_6DOF_DEVSTAT_DET = { 0x72, "6DOF_DEVSTAT_DET", 2, hex, "6DOF Device Status DET", combo_6dof };
const sbdt_def_t sbdt_73_6DOF_ACC01STAT = { 0x73, "6DOF_ACC01STAT", 2, hex, "6DOF ACCO1STAT", combo_6dof };
const sbdt_def_t sbdt_74_6DOF_ACC2ARC0STAT = { 0x74, "6DOF_ACC2ARC0STAT", 2, hex, "6DOF ACC2ARC0STAT", combo_6dof };
const sbdt_def_t sbdt_75_6DOF_ARC12STAT = { 0x75, "6DOF_ARC12STAT", 2, hex, "6DOF ARC12STAT", combo_6dof };
const sbdt_def_t sbdt_76_6DOF_TEMPERATURE = { 0x76, "6DOF_TEMPERATURE", 2, hex, "�C", combo_6dof };
const sbdt_def_t sbdt_77_6DOF_GYRO_X_125DPS = { 0x77, "6DOF_GYRO_X_125DPS", 2, int16bit, "DPS[X]", combo_6dof };
const sbdt_def_t sbdt_78_6DOF_GYRO_Y_125DPS = { 0x78, "6DOF_GYRO_Y_125DPS", 2, int16bit, "DPS[Y]", combo_6dof };
const sbdt_def_t sbdt_79_6DOF_GYRO_Z_125DPS = { 0x79, "6DOF_GYRO_Z_125DPS", 2, int16bit, "DPS[Z]", combo_6dof };
const sbdt_def_t sbdt_7A_6DOF_GYRO_X_350DPS = { 0x7A, "6DOF_GYRO_X_350DPS", 2, int16bit, "DPS[X]", combo_6dof };
const sbdt_def_t sbdt_7B_6DOF_GYRO_Y_350DPS = { 0x7B, "6DOF_GYRO_Y_350DPS", 2, int16bit, "DPS[Y]", combo_6dof };
const sbdt_def_t sbdt_7C_6DOF_GYRO_Z_350DPS = { 0x7C, "6DOF_GYRO_Z_350DPS", 2, int16bit, "DPS[Z]", combo_6dof };
const sbdt_def_t sbdt_7D_6DOF_ACCEL_X_1_5g = { 0x7D, "6DOF_ACCEL_X_1.5g", 2, int16bit, "g[X]", combo_6dof };
const sbdt_def_t sbdt_7E_6DOF_ACCEL_Y_1_5g = { 0x7E, "6DOF_ACCEL_Y_1.5g", 2, int16bit, "g[Y]", combo_6dof };
const sbdt_def_t sbdt_7F_6DOF_ACCEL_Z_1_5g = { 0x7F, "6DOF_ACCEL_Z_1.5g", 2, int16bit, "g[Z]", combo_6dof };
const sbdt_def_t sbdt_80_6DOF_ACCEL_X_6g = { 0x80, "6DOF_ACCEL_X_6.0g", 2, int16bit, "g[X]", combo_6dof };
const sbdt_def_t sbdt_81_6DOF_ACCEL_Y_6g = { 0x81, "6DOF_ACCEL_Y_6.0g", 2, int16bit, "g[Y]", combo_6dof };
const sbdt_def_t sbdt_82_6DOF_ACCEL_Z_6g = { 0x82, "6DOF_ACCEL_Z_6.0g", 2, int16bit, "g[Z]", combo_6dof };
const sbdt_def_t sbdt_83_reserved = { 0x83, "",0, other, "", reserved };
const sbdt_def_t sbdt_84_reserved = { 0x84, "",0, other, "", reserved };
const sbdt_def_t sbdt_85_reserved = { 0x85, "",0, other, "", reserved };

/* Magnetometer Ayomani - SBDT. */
const sbdt_def_t sbdt_86_NMH1000_STATUS = { 0x86, "NMH1000_STATUS", 1, hex, "Magnetic Out Pin State", mag };
const sbdt_def_t sbdt_87_NMH1000_OUT_M_REG = { 0x87, "NMH1000_OUT_M_REG", 1, hex, "Magnetic Field Strength", mag };
const sbdt_def_t sbdt_88_NMH1000_WHO_AM_I = { 0x88, "NMH1000_WHO_AM_I", 1, hex, "Magnetic Who Am I", mag };
const sbdt_def_t sbdt_89_reserved = { 0x89, "",0, other, "", reserved };
const sbdt_def_t sbdt_8A_reserved = { 0x8A, "",0, other, "", reserved };
const sbdt_def_t sbdt_8B_reserved = { 0x8B, "",0, other, "", reserved };
const sbdt_def_t sbdt_8C_reserved = { 0x8C, "",0, other, "", reserved };

/* FXPQ3115BVS Horizon and Family (Altimeter Pressure) - SBDT. */
const sbdt_def_t sbdt_8D_FXPQ3115_STATUS = { 0x8D, "FXPQ3115_STATUS", 0, hex, "TBD", pressure };   //TODO: REVIEW, bytes to read - TBD
const sbdt_def_t sbdt_8E_FXPQ3115_PRESSURE = { 0x8E, "FXPQ3115_PRESSURE", 3, hex, "Pascals", pressure };
const sbdt_def_t sbdt_8F_FXPQ3115_PRESSURE_DELTA = { 0x8F, "FXPQ3115_PRESSURE_DELTA", 3, hex, "Pascals", pressure };
const sbdt_def_t sbdt_90_FXPQ3115_ALTITUDE = { 0x90, "FXPQ3115_ALTITUDE", 3, hex, "Meters", pressure };
const sbdt_def_t sbdt_91_FXPQ3115_ALTITUDE_DELTA = { 0x91, "FXPQ3115_ALTITUDE_DELTA", 3, hex, "Meters", pressure };
const sbdt_def_t sbdt_92_FXPQ3115_TEMPERATURE = { 0x92, "FXPQ3115_TEMPERATURE", 2, hex, "�C", pressure };
const sbdt_def_t sbdt_93_FXPQ3115_TEMPERATURE_DELTA = { 0x93, "FXPQ3115_TEMPERATURE_DELTA", 2, hex, "�C", pressure };
const sbdt_def_t sbdt_94_FXPQ3115_WHO_AM_I = { 0x94, "FXPQ3115_WHO_AM_I", 1, hex, "Pressure Who Am I", pressure };
const sbdt_def_t sbdt_95_FXPQ3115_INT_SOURCE = { 0x95, "FXPQ3115_INT_SOURCE", 1, hex, "TBD", pressure }; //(add text string for every interrupt source active, e.g. SRC_TCHG, SRC_PCHG, etc�)
const sbdt_def_t sbdt_96_reserved = { 0x96, "",0, other, "", reserved };
const sbdt_def_t sbdt_97_reserved = { 0x97, "",0, other, "", reserved };
const sbdt_def_t sbdt_98_reserved = { 0x98, "",0, other, "", reserved };
const sbdt_def_t sbdt_99_reserved = { 0x99, "",0, other, "", reserved };

/* IN100 - BLE Beacon - SBDT. */
const sbdt_def_t sbdt_9A_IN100_VCC = { 0x9A, "IN100_VCC", 1, hex, "Volts", beacon };
const sbdt_def_t sbdt_9B_IN100_TEMPERATURE = { 0x9B, "IN100_TEMPERATURE", 2, hex, "�C", beacon };
const sbdt_def_t sbdt_9C_IN100_1WIRE_COUNT = { 0x9C, "IN100_1WIRE_COUNT", 2, hex, "COUNTS", beacon };
const sbdt_def_t sbdt_9D_IN100_GPIO_STATUS = { 0x9D, "IN100_GPIO_STATUS", 1, hex, "GPIO STATUS", beacon };
const sbdt_def_t sbdt_9E_IN100_GPIO_EDGE_COUNT = { 0x9E, "IN100_GPIO_EDGE_COUNT", 3, hex, "GPIO EDGES", beacon };
const sbdt_def_t sbdt_9F_IN100_ADC_CH0 = { 0x9F, "IN100_ADC_CH0", 2, hex, "IN100_ADC_CH0 [LSB]", beacon };
const sbdt_def_t sbdt_A0_IN100_ADC_CH1 = { 0xA0, "IN100_ADC_CH1", 2, hex, "IN100_ADC_CH1 [LSB]", beacon };
const sbdt_def_t sbdt_A1_IN100_ADC_CH2 = { 0xA1, "IN100_ADC_CH2", 2, hex, "IN100_ADC_CH2 [LSB]", beacon };
const sbdt_def_t sbdt_A2_IN100_ADC_CH3 = { 0xA2, "IN100_ADC_CH3", 2, hex, "IN100_ADC_CH3 [LSB]", beacon };
const sbdt_def_t sbdt_A3_IN100_TIME_STAMP_0 = { 0xA3, "IN100_TIME_STAMP_0", 4, hex, "ALIVE SECONDS", beacon };
const sbdt_def_t sbdt_A4_IN100_TIME_STAMP_1 = { 0xA4, "IN100_TIME_STAMP_1", 4, hex, "ALIVE TIME", beacon };
const sbdt_def_t sbdt_A5_IN100_ADV_COUNT = { 0xA5, "IN100_ADV_COUNT", 4, hex, "ADV EVENTS", beacon };
const sbdt_def_t sbdt_A6_IN100_CUSTOMER_PRODUCT_ID = { 0xA6, "IN100_CUSTOMER_PRODUCT_ID", 4, hex, "PRODUCT ID", beacon };
const sbdt_def_t sbdt_A7_IN100_BLUETOOTH_DEVICE_ADDRESS = { 0xA7, "IN100_BLUETOOTH_DEVICE_ADDRESS", 6, hex, "BLE DEVICE ADDRESS", beacon };
const sbdt_def_t sbdt_A8_reserved = { 0xA8, "",0, other, "", reserved };
const sbdt_def_t sbdt_A9_reserved = { 0xA9, "",0, other, "", reserved };
const sbdt_def_t sbdt_AA_reserved = { 0xAA, "",0, other, "", reserved };
const sbdt_def_t sbdt_AB_reserved = { 0xAB, "",0, other, "", reserved };

/* NTM - TPMS Sensor - SBDT. */
const sbdt_def_t sbdt_AC_NTM_UUID = { 0xAC, "NTM_UUID", 4, hex, "NTM UUID", tpms };
const sbdt_def_t sbdt_AD_NTM_DERIVATIVE_PN = { 0xAD, "NTM_DERIVATIVE_PN", 1, hex, "NTM DERIVATIVE PN", tpms };
const sbdt_def_t sbdt_AE_NTM_FW_VER = { 0xAE, "NTM_FW_VER", 1, hex, "NTM FW VER", tpms };
const sbdt_def_t sbdt_AF_NTM_HW_VER = { 0xAF, "NTM_HW_VER", 3, hex, "NTM HW VER", tpms };
const sbdt_def_t sbdt_B0_NTM_TIRE_LOCATION = { 0xB0, "NTM_TIRE_LOCATION", 1, hex, "(e.g.) FRONT LEFT", tpms };
const sbdt_def_t sbdt_B1_NTM_Pressure_kPa_COMP = { 0xB1, "NTM_Pressure_kPa_COMP", 2, hex, "kPa", tpms };
const sbdt_def_t sbdt_B2_NTM_Pressure_PSI = { 0xB2, "NTM_Pressure_PSI", 1, uint8bit, "PSI", tpms };
const sbdt_def_t sbdt_B3_NTM_AD3 = { 0xB3, "NTM_AD3", 2, uint16bit, "[LSB] ADC ", tpms };
const sbdt_def_t sbdt_B4_NTM_AD4 = { 0xB4, "NTM_AD4", 2, uint16bit, "[LSB] ADC", tpms };
const sbdt_def_t sbdt_B5_NTM_ADC_VREF = { 0xB5, "NTM_ADC_VREF", 2, uint16bit, "[V] ADC VREF ", tpms };
const sbdt_def_t sbdt_B6_NTM_VOLTAGE_COMP = { 0xB6, "NTM_VOLTAGE_COMP", 1, hex, "V", tpms };
const sbdt_def_t sbdt_B7_NTM_TEMPERATURE_COMP = { 0xB7, "NTM_TEMPERATURE_COMP", 1, hex, "�C", tpms };
const sbdt_def_t sbdt_B8_NTM_X = { 0xB8, "NTM_X", 2, hex, "g[Z]", tpms };
const sbdt_def_t sbdt_B9_NTM_X_90g = { 0xB9, "NTM_X_90g", 2, hex, "g[X]", tpms };
const sbdt_def_t sbdt_BA_NTM_X_400g = { 0xBA, "NTM_X_400g", 2, hex, "g", tpms };
const sbdt_def_t sbdt_BB_NTM_X_520g = { 0xBB, "NTM_X_520g", 2, hex, "g", tpms };
const sbdt_def_t sbdt_BC_NTM_X_400g_r2 = { 0xBC, "NTM_X_400g_r2", 2, hex, "g", tpms };
const sbdt_def_t sbdt_BD_NTM_Z = { 0xBD, "NTM_Z", 2, hex, "g[X]", tpms };
const sbdt_def_t sbdt_BE_NTM_Z_90g = { 0xBE, "NTM_Z_90g", 2, hex, "g", tpms };
const sbdt_def_t sbdt_BF_NTM_Z_400g = { 0xBF, "NTM_Z_400g", 2, hex, "g", tpms };
const sbdt_def_t sbdt_C0_NTM_Z_550g = { 0xC0, "NTM_Z_550g", 2, hex, "g", tpms };
const sbdt_def_t sbdt_C1_NTM_SYSTEM_FAULT_MSG = { 0xC1, "NTM_SYSTEM_FAULT_MSG", 0, hex, "NTM SYSTEM FAULT ", tpms };
const sbdt_def_t sbdt_C2_NTM_SYSTEM_FAULT_HISTORY_MSG = { 0xC2, "NTM_SYSTEM_FAULT_HISTORY_MSG ", 0, hex, "NTM SYSTEM FAULT HISTORY", tpms };
const sbdt_def_t sbdt_C3_NTM_ROTATION_PERIOD = { 0xC3, "NTM_ROTATION_PERIOD", 2, uint16bit, "ROTATION PERIOD [mS]", tpms };
const sbdt_def_t sbdt_C4_NTM_ROTATION_CW_MSG = { 0xC4, "NTM_ROTATION_CW_MSG", 0, hex, "CLOCKWISE ROTATION", tpms };
const sbdt_def_t sbdt_C5_NTM_ROTATION_CCW_MSG = { 0xC5, "NTM_ROTATION_CCW_MSG", 0, hex, "COUNTER CLOCKWISE ROTATION", tpms };
const sbdt_def_t sbdt_C6_NTM_ROTATION_COUNT_ROLLOVER_MSG = { 0xC6, "NTM_ROTATION_CNT_ROLLOVER_MSG", 0, hex, "NTM ROT COUNT ROLLOVER HAS OCCURRED", tpms };
const sbdt_def_t sbdt_C7_NTM_ROTATION_COUNTS_MSG = { 0xC7, "NTM_ROTATION_COUNTS_MSG", 4, uint32bit, "NTM ROTATION COUNTS", tpms };
const sbdt_def_t sbdt_C8_NTM_CONTACT_PATCH_mS = { 0xC8, "NTM_CONTACT_PATCH_mS", 2, uint16bit, "NTM CONTACT PATCH DURATION [mS]", tpms };
const sbdt_def_t sbdt_C9_NTM_CONTACT_PATCH_DEG = { 0xC9, "NTM_CONTACT_PATCH_DEG", 2, uint16bit, "NTM_CONTACT_PATCH_DEG", tpms };
const sbdt_def_t sbdt_CA_NTM_TREAD_DEPTH = { 0xCA, "NTM_TREAD_DEPTH", 1, uint8bit, "NTM TREAD DEPTH [mm]", tpms };
const sbdt_def_t sbdt_CB_NTM_TIRE_LOAD = { 0xCB, "NTM_TIRE_LOAD", 2, uint16bit, "NTM TIRE LOAD [kg]", tpms };
const sbdt_def_t sbdt_CC_NTM_SLIP_ANGLE = { 0xCC, "NTM_SLIP_ANGLE", 2, uint16bit, "NTM SLIP ANGLE [Degrees of Rotation]", tpms };
const sbdt_def_t sbdt_CD_NTM_RAPID_DECOMPRESSION_MSG = { 0xCD, "NTM_RAPID_DECOMPRESSION_MSG", 0, hex, "NTM RAPID DECOMPRESSION DETECTED", tpms };
const sbdt_def_t sbdt_CE_NTM_SHOCK_DETECTED_IN_X_MSG = { 0xCE, "NTM_SHOCK_DETECTED_IN_X_MSG", 0, hex, "NTM LATERAL SHOCK DETECTED", tpms };
const sbdt_def_t sbdt_CF_NTM_SHOCK_DETECTED_IN_Z_MSG = { 0xCF, "NTM_SHOCK_DETECTED_IN_Z_MSG", 0, hex, "NTM RADIAL SHOCK DETECTED", tpms };
const sbdt_def_t sbdt_D0_NTM_DELAMINATION_WARNING_MSG = { 0xD0, "NTM_DELAMINATION_WARNING_MSG", 0, hex, "NTM DELAMINATION WARNING", tpms };
const sbdt_def_t sbdt_D1_reserved = { 0xD1, "",0, other, "", reserved };
const sbdt_def_t sbdt_D2_reserved = { 0xD2, "",0, other, "", reserved };
const sbdt_def_t sbdt_D3_reserved = { 0xD3, "",0, other, "", reserved };
const sbdt_def_t sbdt_D4_reserved = { 0xD4, "",0, other, "", reserved };
const sbdt_def_t sbdt_D5_reserved = { 0xD5, "",0, other, "", reserved };

/* REFLASH Acknowledge shared by NTM & NBP - SBDT. */
const sbdt_def_t sbdt_D6_RELFASH_ACK_ENTER_BOOT_MODE = { 0xD6, "RELFASH_ACK_ENTER_BOOT_MODE", 6, hex, "n.a.", tpms_reflash };
const sbdt_def_t sbdt_D7_RELFASH_ACK_VERIFY_COMMUNICATION = { 0xD7, "RELFASH_ACK_VERIFY_COMMUNICATION", 2, hex, "", tpms_reflash };
const sbdt_def_t sbdt_D8_REFLASH_ACK_READ_MEMORY = { 0xD8, "REFLASH_ACK_READ_MEMORY", 21, hex, "n.a. ", tpms_reflash };  //read bytes --> 6 to 21, TODO: REVIEW
const sbdt_def_t sbdt_D9_REFLASH_ACK_ERASE_MEMORY = { 0xD9, "REFLASH_ACK_ERASE_MEMORY", 5, hex, "", tpms_reflash };
const sbdt_def_t sbdt_DA_REFLASH_ACK_PROGRAM_MEMERY = { 0xDA, "REFLASH_ACK_PROGRAM_MEMERY", 5, hex, "", tpms_reflash };
const sbdt_def_t sbdt_DB_REFLASH_ACK_RETURN_TO_APP_MODE = { 0xDB, "REFLASH_ACK_RETURN_TO_APP_MODE", 2, hex, "", tpms_reflash };
const sbdt_def_t sbdt_DC_reserved = { 0xDC, "",0, other, "", reserved };
const sbdt_def_t sbdt_DD_reserved = { 0xDD, "",0, other, "", reserved };
const sbdt_def_t sbdt_DE_reserved = { 0xDE, "",0, other, "", reserved };
const sbdt_def_t sbdt_DF_reserved = { 0xDF, "",0, other, "", reserved };

/* NBP Battery Pressure Monitor System - SBDT. */
const sbdt_def_t sbdt_E0_NBP_UUID = { 0xE0, "NBP_UUID", 4, hex, "NBP UUID",bpms };
const sbdt_def_t sbdt_E1_NBP_DERIVATIVE_PN = { 0xE1, "NBP_DERIVATIVE_PNR", 1, hex, "NBP DERIVATIVE PN",bpms };
const sbdt_def_t sbdt_E2_NBP_FW_VER = { 0xE2, "NBP_FW_VER", 1, hex, "NBP FW VER",bpms };
const sbdt_def_t sbdt_E3_NBP_HW_VER = { 0xE3, "NBP_HW_VER", 3, hex, "NBP HW VER",bpms };
const sbdt_def_t sbdt_E4_NBP_STATUS = { 0xE4, "NBP_STATUS", 1, hex, "NBP Status @0x0055",bpms };
const sbdt_def_t sbdt_E5_NBP_SENSTATUS = { 0xE5, "NBP_SENSTATUS", 1, hex, "NBP Sensor Status @0x0056",bpms };
const sbdt_def_t sbdt_E6_NBP_VOLTAGE_COMP = { 0xE6, "NBP_VOLTAGE_COMP", 1, hex, "V",bpms };
const sbdt_def_t sbdt_E7_NBP_PRESSURE_kPa_COMP = { 0xE7, "NBP_PRESSURE_kPa_COMP", 2, hex, "kPa",bpms };
const sbdt_def_t sbdt_E8_NBP_TEMPERATURE_COMP = { 0xE8, "NBP_TEMPERATURE_COMP", 1, hex, "�C", bpms };
const sbdt_def_t sbdt_E9_NBP_PRESSURE_kPa_AVERAGE = { 0xE9, "NBP_PRESSURE_kPa_AVERAGE", 2, hex, "kPa",bpms };
const sbdt_def_t sbdt_EA_NBP_TEMPERATURE_AVERAGE = { 0xEA, "NBP_TEMPERATURE_AVERAGE", 1, hex, "�C",bpms };
const sbdt_def_t sbdt_EB_NBP_PRESSURE_CHANGE_RATE = { 0xEB, "NBP_PRESSURE_CHANGE_RATE", 2, hex, "kPa / second",bpms };
const sbdt_def_t sbdt_EC_NBP_TEMP_CHANGE_RATE = { 0xEC, "NBP_TEMP_CHANGE_RATE", 1, hex, "�C / second",bpms };
const sbdt_def_t sbdt_ED_NBP_ACCEL_X = { 0xED, "NBP_ACCEL_X", 2, hex, "g[X]",bpms };
const sbdt_def_t sbdt_EE_NBP_ACCEL_Z = { 0xEE, "NBP_ACCEL_Z", 2, hex, "g[Z]",bpms };
const sbdt_def_t sbdt_EF_NBP_VENT_OPEN_MSG = { 0xEF, "NBP_VENT_OPEN_MSG", 0, hex, "NBP VENT OPEN DETECTED",bpms };
const sbdt_def_t sbdt_F0_NBP_VENT_OPEN_HISTORY_MSG = { 0xF0, "NBP_VENT_OPEN_HISTORY_MSG", 0, hex, "NBP_VENT_OPEN_HISTORY",bpms };
const sbdt_def_t sbdt_F1_reserved = { 0xF1, "",0, other, "", reserved };
const sbdt_def_t sbdt_F2_reserved = { 0xF2, "",0, other, "", reserved };
const sbdt_def_t sbdt_F3_reserved = { 0xF3, "",0, other, "", reserved };
const sbdt_def_t sbdt_F4_reserved = { 0xF4, "",0, other, "", reserved };
const sbdt_def_t sbdt_F5_reserved = { 0xF5, "",0, other, "", reserved };
const sbdt_def_t sbdt_F6_reserved = { 0xF6, "",0, other, "", reserved };
const sbdt_def_t sbdt_F7_reserved = { 0xF7, "",0, other, "", reserved };
const sbdt_def_t sbdt_F8_reserved = { 0xF8, "",0, other, "", reserved };
const sbdt_def_t sbdt_F9_reserved = { 0xF9, "",0, other, "", reserved };
const sbdt_def_t sbdt_FA_reserved = { 0xFA, "",0, other, "", reserved };

/* PAGING definitions - SBDT. */
const sbdt_def_t sbdt_FB_Page_1_Prefix = { 0xFB, "Page 1 Prefix", 1, hex, "n.a.",paging };
const sbdt_def_t sbdt_FC_Page_2_Prefix = { 0xFC, "Page 2 Prefix", 1, hex, "n.a.",paging };
const sbdt_def_t sbdt_FD_Page_3_Prefix = { 0xFD, "Page 3 Prefix", 1, hex, "n.a.",paging };
const sbdt_def_t sbdt_FE_Page_4_Prefix = { 0xFE, "Page 4 Prefix", 1, hex, "n.a.",paging };
const sbdt_def_t sbdt_FF_SBDT_INVALID = { 0xFF, "SBDT_INVALID", 0, hex, "Undefined SBDT Errror",paging };


const sbdt_def_t *sbdt_list[] =
{
   //  Included the index0 (base) to keep the same
   //  * index than SBDT definitions in excel spreadsheet
   //  
    &sbdt_00_reserved,
    &sbdt_01_UTF8_string,
    &sbdt_02_Fixed_STATUS,
    &sbdt_03_Fixed_WARNING,
    &sbdt_04_Fixed_CRITICAL,
    &sbdt_05_Fixed_TEMPERATURE,
    &sbdt_06_Fixed_RECHARGE,
    &sbdt_07_Fixed_BATTERY,
    &sbdt_08_Fixed_VOLTAGE,
    &sbdt_09_Fixed_LOW,
    &sbdt_0A_Fixed_HIGH,
    &sbdt_0B_Fixed_Volts,
    &sbdt_0C_Fixed_Amps,
    &sbdt_0D_Fixed_Seconds,
    &sbdt_0E_Fixed_Watts,
    &sbdt_0F_Fixed_dBm,
    &sbdt_10_Fixed_dBA_SPL,
    &sbdt_11_Fixed_DEGREE_OFF_OF_VERTICAL,
    &sbdt_12_Fixed_DEGREE_OFF_OF_HORIZONTAL,
    &sbdt_13_Fixed_GPS_COORDINATES,
    &sbdt_14_Fixed_Lux,
    &sbdt_15_Fixed_Candela,
    &sbdt_16_Fixed_Gauss,
    &sbdt_17_Fixed_Tesla,
    &sbdt_18_Fixed_PSI,
    &sbdt_19_Fixed_Pascal,
    &sbdt_1A_Fixed_Meters,
    &sbdt_1B_Fixed_Meters_per_second,
    &sbdt_1C_Fixed_Meters_per_second_2,
    &sbdt_1D_Fixed_grams,
    &sbdt_1E_Fixed_mg,
    &sbdt_1F_Fixed_Newton,
    &sbdt_20_Fixed_Kilogram,
    &sbdt_21_Fixed_Acceleration_Events,
    &sbdt_22_Fixed_Temperature_Events,
    &sbdt_23_Fixed_Rate_Events,
    &sbdt_24_Fixed_Pressure_Events,
    &sbdt_25_Fixed_Altitude_Events,
    &sbdt_26_Fixed_Magnetic_Events,
    &sbdt_27_Fixed_PPM,
    &sbdt_28_Fixed_HF,
    &sbdt_29_Fixed_PF5,
    &sbdt_2A_Fixed_POF3,
    &sbdt_2B_Fixed_CO,
    &sbdt_2C_CO2,
    &sbdt_2D_reserved,
    &sbdt_2E_reserved,
    &sbdt_2F_reserved,
    &sbdt_30_reserved,
    &sbdt_31_reserved,
    &sbdt_32_reserved,
    &sbdt_33_reserved,
    &sbdt_34_reserved,
    &sbdt_35_Common_Numeric,
    &sbdt_36_Common_Numeric,
    &sbdt_37_Common_Numeric,
    &sbdt_38_Common_Numeric,
    &sbdt_39_reserved,
    &sbdt_3A_reserved,
    &sbdt_3B_reserved,
    &sbdt_3C_reserved,
    &sbdt_3D_FXLS8974_INT_STATUS,
    &sbdt_3E_FXLS8974_TEMP_OUT,
    &sbdt_3F_FXLS8974_VECM_2g,
    &sbdt_40_FXLS8974_XYZ_2g,
    &sbdt_41_FXLS8974_X_2g,
    &sbdt_42_FXLS8974_Y_2g,
    &sbdt_43_FXLS8974_Z_2g,
    &sbdt_44_FXLS8974_VECM_4g,
    &sbdt_45_FXLS8974_XYZ_4g,
    &sbdt_46_FXLS8974_X_4g,
    &sbdt_47_FXLS8974_Y_4g,
    &sbdt_48_FXLS8974_Z_4g,
    &sbdt_49_FXLS8974_VECM_8g,
    &sbdt_4A_FXLS8974_XYZ_8g,
    &sbdt_4B_FXLS8974_X_8g,
    &sbdt_4C_FXLS8974_Y_8g,
    &sbdt_4D_FXLS8974_Z_8g,
    &sbdt_4E_FXLS8974_VECM_16g,
    &sbdt_4F_FXLS8974_XYZ_16g,
    &sbdt_50_FXLS8974_X_16g,
    &sbdt_51_FXLS8974_Y_16g,
    &sbdt_52_FXLS8974_Z_16g,
    &sbdt_53_FXLS8974_PROD_REV,
    &sbdt_54_FXLS8974_WHO_AM_I,
    &sbdt_55_FXLS8974_ORIENT_STATUS,
    &sbdt_56_reserved,
    &sbdt_57_reserved,
    &sbdt_58_reserved,
    &sbdt_59_reserved,
    &sbdt_5A_4DOF_COUNT,
    &sbdt_5B_4DOF_DEVSTAT0,
    &sbdt_5C_4DOF_DEVSTAT1,
    &sbdt_5D_4DOF_DEVSTAT2,
    &sbdt_5E_4DOF_DEVSTAT3,
    &sbdt_5F_4DOF_TEMPERATURE,
    &sbdt_60_4DOF_GYRO_X_125DPS,
    &sbdt_61_4DOF_GYRO_Y_125DPS,
    &sbdt_62_4DOF_GYRO_Z_125DPS,
    &sbdt_63_4DOF_GYRO_X_350DPS,
    &sbdt_64_4DOF_GYRO_Y_350DPS,
    &sbdt_65_4DOF_GYRO_Z_350DPS,
    &sbdt_66_4DOF_ACCEL_X_1_5g,
    &sbdt_67_4DOF_ACCEL_Y_1_5g,
    &sbdt_68_4DOF_ACCEL_Z_1_5g,
    &sbdt_69_4DOF_ACCEL_X_24g,
    &sbdt_6A_4DOF_ACCEL_Y_24g,
    &sbdt_6B_4DOF_ACCEL_Z_24g,
    &sbdt_6C_reserved,
    &sbdt_6D_reserved,
    &sbdt_6E_reserved,
    &sbdt_6F_reserved,
    &sbdt_70_6DOF_COUNT,
    &sbdt_71_6DOF_DEVSTAT_SUM,
    &sbdt_72_6DOF_DEVSTAT_DET,
    &sbdt_73_6DOF_ACC01STAT,
    &sbdt_74_6DOF_ACC2ARC0STAT,
    &sbdt_75_6DOF_ARC12STAT,
    &sbdt_76_6DOF_TEMPERATURE,
    &sbdt_77_6DOF_GYRO_X_125DPS,
    &sbdt_78_6DOF_GYRO_Y_125DPS,
    &sbdt_79_6DOF_GYRO_Z_125DPS,
    &sbdt_7A_6DOF_GYRO_X_350DPS,
    &sbdt_7B_6DOF_GYRO_Y_350DPS,
    &sbdt_7C_6DOF_GYRO_Z_350DPS,
    &sbdt_7D_6DOF_ACCEL_X_1_5g,
    &sbdt_7E_6DOF_ACCEL_Y_1_5g,
    &sbdt_7F_6DOF_ACCEL_Z_1_5g,
    &sbdt_80_6DOF_ACCEL_X_6g,
    &sbdt_81_6DOF_ACCEL_Y_6g,
    &sbdt_82_6DOF_ACCEL_Z_6g,
    &sbdt_83_reserved,
    &sbdt_84_reserved,
    &sbdt_85_reserved,
    &sbdt_86_NMH1000_STATUS,
    &sbdt_87_NMH1000_OUT_M_REG,
    &sbdt_88_NMH1000_WHO_AM_I,
    &sbdt_89_reserved,
    &sbdt_8A_reserved,
    &sbdt_8B_reserved,
    &sbdt_8C_reserved,
    &sbdt_8D_FXPQ3115_STATUS,
    &sbdt_8E_FXPQ3115_PRESSURE,
    &sbdt_8F_FXPQ3115_PRESSURE_DELTA,
    &sbdt_90_FXPQ3115_ALTITUDE,
    &sbdt_91_FXPQ3115_ALTITUDE_DELTA,
    &sbdt_92_FXPQ3115_TEMPERATURE,
    &sbdt_93_FXPQ3115_TEMPERATURE_DELTA,
    &sbdt_94_FXPQ3115_WHO_AM_I,
    &sbdt_95_FXPQ3115_INT_SOURCE,
    &sbdt_96_reserved,
    &sbdt_97_reserved,
    &sbdt_98_reserved,
    &sbdt_99_reserved,
    &sbdt_9A_IN100_VCC,
    &sbdt_9B_IN100_TEMPERATURE,
    &sbdt_9C_IN100_1WIRE_COUNT,
    &sbdt_9D_IN100_GPIO_STATUS,
    &sbdt_9E_IN100_GPIO_EDGE_COUNT,
    &sbdt_9F_IN100_ADC_CH0,
    &sbdt_A0_IN100_ADC_CH1,
    &sbdt_A1_IN100_ADC_CH2,
    &sbdt_A2_IN100_ADC_CH3,
    &sbdt_A3_IN100_TIME_STAMP_0,
    &sbdt_A4_IN100_TIME_STAMP_1,
    &sbdt_A5_IN100_ADV_COUNT,
    &sbdt_A6_IN100_CUSTOMER_PRODUCT_ID,
    &sbdt_A7_IN100_BLUETOOTH_DEVICE_ADDRESS,
    &sbdt_A8_reserved,
    &sbdt_A9_reserved,
    &sbdt_AA_reserved,
    &sbdt_AB_reserved,
    &sbdt_AC_NTM_UUID,
    &sbdt_AD_NTM_DERIVATIVE_PN,
    &sbdt_AE_NTM_FW_VER,
    &sbdt_AF_NTM_HW_VER,
    &sbdt_B0_NTM_TIRE_LOCATION,
    &sbdt_B1_NTM_Pressure_kPa_COMP,
    &sbdt_B2_NTM_Pressure_PSI,
    &sbdt_B3_NTM_AD3,
    &sbdt_B4_NTM_AD4,
    &sbdt_B5_NTM_ADC_VREF,
    &sbdt_B6_NTM_VOLTAGE_COMP,
    &sbdt_B7_NTM_TEMPERATURE_COMP,
    &sbdt_B8_NTM_X,
    &sbdt_B9_NTM_X_90g,
    &sbdt_BA_NTM_X_400g,
    &sbdt_BB_NTM_X_520g,
    &sbdt_BC_NTM_X_400g_r2,
    &sbdt_BD_NTM_Z,
    &sbdt_BE_NTM_Z_90g,
    &sbdt_BF_NTM_Z_400g,
    &sbdt_C0_NTM_Z_550g,
    &sbdt_C1_NTM_SYSTEM_FAULT_MSG,
    &sbdt_C2_NTM_SYSTEM_FAULT_HISTORY_MSG,
    &sbdt_C3_NTM_ROTATION_PERIOD,
    &sbdt_C4_NTM_ROTATION_CW_MSG,
    &sbdt_C5_NTM_ROTATION_CCW_MSG,
    &sbdt_C6_NTM_ROTATION_COUNT_ROLLOVER_MSG,
    &sbdt_C7_NTM_ROTATION_COUNTS_MSG,
    &sbdt_C8_NTM_CONTACT_PATCH_mS,
    &sbdt_C9_NTM_CONTACT_PATCH_DEG,
    &sbdt_CA_NTM_TREAD_DEPTH,
    &sbdt_CB_NTM_TIRE_LOAD,
    &sbdt_CC_NTM_SLIP_ANGLE,
    &sbdt_CD_NTM_RAPID_DECOMPRESSION_MSG,
    &sbdt_CE_NTM_SHOCK_DETECTED_IN_X_MSG,
    &sbdt_CF_NTM_SHOCK_DETECTED_IN_Z_MSG,
    &sbdt_D0_NTM_DELAMINATION_WARNING_MSG,
    &sbdt_D1_reserved,
    &sbdt_D2_reserved,
    &sbdt_D3_reserved,
    &sbdt_D4_reserved,
    &sbdt_D5_reserved,
    &sbdt_D6_RELFASH_ACK_ENTER_BOOT_MODE,
    &sbdt_D7_RELFASH_ACK_VERIFY_COMMUNICATION,
    &sbdt_D8_REFLASH_ACK_READ_MEMORY,
    &sbdt_D9_REFLASH_ACK_ERASE_MEMORY,
    &sbdt_DA_REFLASH_ACK_PROGRAM_MEMERY,
    &sbdt_DB_REFLASH_ACK_RETURN_TO_APP_MODE,
    &sbdt_DC_reserved,
    &sbdt_DD_reserved,
    &sbdt_DE_reserved,
    &sbdt_DF_reserved,
    &sbdt_E0_NBP_UUID,
    &sbdt_E1_NBP_DERIVATIVE_PN,
    &sbdt_E2_NBP_FW_VER,
    &sbdt_E3_NBP_HW_VER,
    &sbdt_E4_NBP_STATUS,
    &sbdt_E5_NBP_SENSTATUS,
    &sbdt_E6_NBP_VOLTAGE_COMP,
    &sbdt_E7_NBP_PRESSURE_kPa_COMP,
    &sbdt_E8_NBP_TEMPERATURE_COMP,
    &sbdt_E9_NBP_PRESSURE_kPa_AVERAGE,
    &sbdt_EA_NBP_TEMPERATURE_AVERAGE,
    &sbdt_EB_NBP_PRESSURE_CHANGE_RATE,
    &sbdt_EC_NBP_TEMP_CHANGE_RATE,
    &sbdt_ED_NBP_ACCEL_X,
    &sbdt_EE_NBP_ACCEL_Z,
    &sbdt_EF_NBP_VENT_OPEN_MSG,
    &sbdt_F0_NBP_VENT_OPEN_HISTORY_MSG,
    &sbdt_F1_reserved,
    &sbdt_F2_reserved,
    &sbdt_F3_reserved,
    &sbdt_F4_reserved,
    &sbdt_F5_reserved,
    &sbdt_F6_reserved,
    &sbdt_F7_reserved,
    &sbdt_F8_reserved,
    &sbdt_F9_reserved,
    &sbdt_FA_reserved,
    &sbdt_FB_Page_1_Prefix,
    &sbdt_FC_Page_2_Prefix,
    &sbdt_FD_Page_3_Prefix,
    &sbdt_FE_Page_4_Prefix,
    &sbdt_FF_SBDT_INVALID
};

extern ble_payload_t decoded_payload;

//Decode Full Payload
uint8_t decode_mfr_data(HCI_LE_Advertising_Report* report, ble_payload_t* decoded, char *final_str)
{
    //first Field
    uint8_t mfr_data_len = 0;
    uint8_t index = 0;

    // Decode each SBDT
    sbdt_def_t sbdt_def;
    uint8_t sbdt_id;
    uint8_t sbdt_data[20];
    char decoded_data[100];
    uint8_t sbdt_index;

    mfr_data_len = report->ADV_Data.mfr_data_len;

    index = 3; /* Start with index = 3 as the three first bytes are mfr_id1, mfrid0, payload_ver */
    sbdt_index = 0;
    while (index < mfr_data_len)
    {
        //sbdt_id = decoded->mfr_data[index++];  // Get SBDT_ID
        sbdt_id = report->ADV_Data.mfr_data[index++];  // Get SBDT_ID
        sbdt_def = *sbdt_list[sbdt_id];           // Get SBDT Definition based on SBDT ID.

        memset(sbdt_data, 0, sizeof(sbdt_data)); //clean array
        memset(decoded_data, 0, sizeof(decoded_data)); //clean array

        if (sbdt_def.bytes_to_read > 0)
        {
            /* Get the sbdt data */
            for (uint8_t i = 0; i < sbdt_def.bytes_to_read; i++)
            {
                sbdt_data[i] = report->ADV_Data.mfr_data[index++]; //increment index
                
                // In the case of SBTD = 0x01, break the loop when the character '\0' is found.
                if (sbdt_id == 0x01 && sbdt_data[i] == '\0')
                    break;

            }
        }

        bool status = decode_sbdt(sbdt_data, decoded_data, sbdt_def);
        (void)status;

     //   printf("\r\n      >> SBDT: 0x%02x -> %s",sbdt_id, decoded_data);
     //   strcat(final_str, decoded_data); /* generate final string per report */

        report->ADV_Data.sbdt[sbdt_index].id = sbdt_id;
        strncpy(report->ADV_Data.sbdt[sbdt_index].data, decoded_data, strlen(decoded_data));
       
        sbdt_index++;
        report->ADV_Data.sbdt_qty = sbdt_index;  //total of SBDT detected in report.
    }

    return 0;
}


//data -> contains the data related to a sbdt id
//decoded -> is the decoded sbdt in string format, ready for print
//sbdt_def -> contains all the definition for decoding the data passed
//            accordingly.
bool decode_sbdt(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    switch (sbdt_def.sbdt_algo)
    {
    case str:
        string_numeric_algo(data, decoded, sbdt_def);

        break;

    case numeric:
        generic_numeric_algo(data, decoded, sbdt_def);

        break;

    case lowg_3axis:
        lowg_3axis_algo(data, decoded, sbdt_def);

        break;

    case combo_4dof:
        combo_4dof_algo(data, decoded, sbdt_def);

        break;

    case combo_6dof:
        combo_6dof_algo(data, decoded, sbdt_def);

        break;

    case mag:
        nmh1000_algo(data, decoded, sbdt_def);

        break;

    case pressure:
        mpl3115_algo(data, decoded, sbdt_def);

        break;

    case beacon:
        in100_algo(data, decoded, sbdt_def);

        break;

    case tpms:
        ntm88_algo(data, decoded, sbdt_def);

        break;

    case tpms_reflash:
        ntm88_reflash_algo(data, decoded, sbdt_def);

        break;

    case bpms:
        nbp8_algo(data, decoded, sbdt_def);

        break;

    case paging:
        paging_algo(data, decoded, sbdt_def);

        break;

    case reserved:
        printf("\n\n[RESERVED]: This SBDT is still Reserved, update the SBDT Definition and add an implementation. [SBDT_ID]: 0x%x\n\n", sbdt_def.ID);

        break;

    default:
        printf("\n[ERROR]: Algorithm not recognized [SBDT_ID]: 0x%x\n", sbdt_def.ID);
        break;
    }

    return false;
}

