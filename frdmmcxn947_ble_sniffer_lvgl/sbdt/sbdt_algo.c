/*
 * Copyright 2024-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "sbdt_algo.h"


/* *******************************************************************************************************
 *                                  STRINGS AND NUMERICS SBDT ALGO                                       *
 ******************************************************************************************************* */
void string_numeric_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{
    /* Common variables per algo */
    char temp[50];
    uint8_t UTF8_string_len;

    /* String of UTF - 8 Characters */
    if (sbdt_def.ID == 0x01)
    {
        uint8_t i=0;

        /* Length Varies, read bytes until ETX(end of text) '\0' character is encountered */
        for (i=0; i<31 ; i++)
        {
            if (data[i]!= '\0')
                temp[i] = data[i]; //copy string byte to byte
            else
            {
                UTF8_string_len = i;
                break;
            }
            // i contains the lenght of the UTF8 String.
        }
        temp[i] = '\0';

        strcpy(decoded, temp);  // copy the UTF8 Stringn into
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* Fixed Text String - STATUS */
    else if (sbdt_def.ID == 0x02)
    {
        strcpy(decoded, STRING_STATUS); 
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - WARNING */
    else if (sbdt_def.ID == 0x03)
    {
        strcpy(decoded, STRING_WARNING);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - CRITICAL */
    else if (sbdt_def.ID == 0x04)
    {
        strcpy(decoded, STRING_CRITICAL);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - TEMPERATURE */
    else if (sbdt_def.ID == 0x05)
    {
        strcpy(decoded, STRING_TEMPERATURE);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - RE-CHARGE */
    else if (sbdt_def.ID == 0x06)
    {
        strcpy(decoded, STRING_RE_CHARGE);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - BATTERY */
    else if (sbdt_def.ID == 0x07)
    {
        strcpy(decoded, STRING_BATTERY);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - VOLTAGE */
    else if (sbdt_def.ID == 0x08)
    {
        strcpy(decoded, STRING_VOLTAGE);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - LOW */
    else if (sbdt_def.ID == 0x09)
    {
        strcpy(decoded, STRING_LOW);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - HIGH */
    else if (sbdt_def.ID == 0x0A)
    {
        strcpy(decoded, STRING_HIGH);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - VOLTS */
    else if (sbdt_def.ID == 0x0B)
    {
        strcpy(decoded, STRING_VOLTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - AMPS */
    else if (sbdt_def.ID == 0x0C)
    {
        strcpy(decoded, STRING_AMPS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - SECONDS */
    else if (sbdt_def.ID == 0x0D)
    {
        strcpy(decoded, STRING_SECONDS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - WATTS */
    else if (sbdt_def.ID == 0x0E)
    {
        strcpy(decoded, STRING_WATTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - DBM */
    else if (sbdt_def.ID == 0x0F)
    {
        strcpy(decoded, STRING_DBM);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - dBA SPL */
    else if (sbdt_def.ID == 0x10)
    {
        strcpy(decoded, STRING_DBA_SPL);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Degrees off of Vertical */
    else if (sbdt_def.ID == 0x11)
    {
        strcpy(decoded, STRING_DEG_OFF_OF_VERTICAL);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Deg. off of Horizontal */
    else if (sbdt_def.ID == 0x12)
    {
        strcpy(decoded, STRING_DEG_OFF_OF_HORIZONTAL);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - GPS Coordinates */
    else if (sbdt_def.ID == 0x13)
    {
        strcpy(decoded, STRING_GPS_COORD);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Lux */
    else if (sbdt_def.ID == 0x14)
    {
        strcpy(decoded, STRING_LUX);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Candela */
    else if (sbdt_def.ID == 0x15)
    {
        strcpy(decoded, STRING_CANDELA);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Gauss */
    else if (sbdt_def.ID == 0x16)
    {
        strcpy(decoded, STRING_GAUSS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Tesla */
    else if (sbdt_def.ID == 0x17)
    {
        strcpy(decoded, STRING_TESLA);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

    /* Fixed Text String - PSI */
    else if (sbdt_def.ID == 0x18)
    {
        strcpy(decoded, STRING_PSI);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Pascal */
    else if (sbdt_def.ID == 0x19)
    {
        strcpy(decoded, STRING_PASCAL);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Meters */
    else if (sbdt_def.ID == 0x1A)
    {
        strcpy(decoded, STRING_METERS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Meters / Second */
    else if (sbdt_def.ID == 0x1B)
    {
        strcpy(decoded, STRING_METER_PER_SECOND);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Meters / Second2 */
    else if (sbdt_def.ID == 0x1C)
    {
        strcpy(decoded, STRING_METER_PER_SECOND_SQ);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - grams */
    else if (sbdt_def.ID == 0x1D)
    {
        strcpy(decoded, STRING_GRAMS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - mg */
    else if (sbdt_def.ID == 0x1E)
    {
        strcpy(decoded, STRING_MG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Newton */
    else if (sbdt_def.ID == 0x1F)
    {
        strcpy(decoded, STRING_NEWTON);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Kilogram */
    else if (sbdt_def.ID == 0x20)
    {
        strcpy(decoded, STRING_KILOGRAM);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Acceleration Events */
    else if (sbdt_def.ID == 0x21)
    {
        strcpy(decoded, STRING_ACCEL_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Temperature Events */
    else if (sbdt_def.ID == 0x22)
    {
        strcpy(decoded, STRING_TEMP_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Rate Events */
    else if (sbdt_def.ID == 0x23)
    {
        strcpy(decoded, STRING_RATE_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Pressure Events */
    else if (sbdt_def.ID == 0x24)
    {
        strcpy(decoded, STRING_PRESSURE_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Altitude Events */
    else if (sbdt_def.ID == 0x25)
    {
        strcpy(decoded, STRING_ALTITUDE_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Magnetic Events */
    else if (sbdt_def.ID == 0x26)
    {
        strcpy(decoded, STRING_MAGNETIC_EVENTS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - PPM */
    else if (sbdt_def.ID == 0x27)
    {
        strcpy(decoded, STRING_PPM);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Hyrogen Fluoride (HF) */
    else if (sbdt_def.ID == 0x28)
    {
        strcpy(decoded, STRING_HYDROGEN_FLUORIDE_HF);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Phsophorus Pentafluoride (PF5) */
    else if (sbdt_def.ID == 0x29)
    {
        strcpy(decoded, STRING_PHOSPHORUS_PENTAFLUORIDE_PF5);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Phosphoryl Fluoride (POF3) */
    else if (sbdt_def.ID == 0x2A)
    {
        strcpy(decoded, STRING_PHOSPORYL_FLUORIDE_POF3);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Carbon Monoxide (CO) */
    else if (sbdt_def.ID == 0x2B)
    {
        strcpy(decoded, STRING_CARBON_MONOXIDE_CO);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* Fixed Text String - Carbon Dioxide (CO2) */
    else if (sbdt_def.ID == 0x2C)
    {
        strcpy(decoded, STRING_CARBON_DIOXIDE_CO2);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID >= 0x2D) && (sbdt_def.ID <= 0x34))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

    (void)UTF8_string_len;

}

/* *******************************************************************************************************
 *                                  STRINGS AND NUMERICS SBDT ALGO                                       *
 ******************************************************************************************************* */
void generic_numeric_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{
    /* Common variables per algo */
    char temp[50];

    /* Common numeric data format: 0 to 255 */
    if (sbdt_def.ID == 0x35)
    {
        uint8_t u8_value = data[0];
        snprintf(temp, sizeof(temp), "%u", u8_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);                   /* Insert space char */

    }

    /* Common numeric data format: -128 to 127 */
    else if (sbdt_def.ID == 0x36)
    {
        int8_t i8_value = data[0];
        snprintf(temp, sizeof(temp), "%i", i8_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);                   /* Insert space char */

    }

    /* Common numeric data format: 0 to 65535 */
    else if (sbdt_def.ID == 0x37)
    {
        uint16_t u16_value = (data[0] << 8) + data[1];
        snprintf(temp, sizeof(temp), "%u", u16_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);                   /* Insert space char */

    }

    /* Common numeric data format: -32768 to +32767 */
    else if (sbdt_def.ID == 0x38)
    {
        int16_t i16_value = (data[0] << 8) + data[1];
        snprintf(temp, sizeof(temp), "%i", i16_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);                   /* Insert space char */

    }

    else if ((sbdt_def.ID >= 0x39) && (sbdt_def.ID <= 0x3C))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

}


/* *******************************************************************************************************
 *                                  LOWG 3 AXIS SBDT ALGO                                                *
 ******************************************************************************************************* */
void lowg_3axis_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def) {

    /* Common variables per algo */
    float sensitivity;
    char temp[50];
    uint16_t accel_x, accel_y, accel_z, vecm;
    uint8_t int_status, temp_out;
    float test;
    uint8_t prod_rev;
    uint8_t who_am_i;
    uint8_t orient_status;

    if (sbdt_def.ID == 0x3D) /* FXLS8974_INT_STATUS */
    {
        // 1 bytes
        int_status = data[0];

        for (uint8_t i = 0; i < 8; i++) {
            if ((int_status >> i) & 0x01) {
                //Status ON
            }
        }

        snprintf(temp, sizeof(temp), "0x%X", int_status);
        strcpy(decoded, FXLS8974_INT_STATUS); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if (sbdt_def.ID == 0x3E) /* FXLS8974_TEMP_OUT */
    {
        // 1 bytes
        temp_out = data[0];

        test = twos_complement(temp_out, 8) - 25; //degC
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, TEMPERATURE_DEGC);  //"degC"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if (sbdt_def.ID == 0x3F) /* FXLS8974_VECM_2g */
    {
        // 2 bytes
        sensitivity = 0.98; //mg/LSB
        vecm = (data[0] + (data[1] << 8));

        test = twos_complement(vecm, 12) * sensitivity;
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, VECTOR_MAGNITUDE_UNIT);  //"mGVectM"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID == 0x40) || (sbdt_def.ID == 0x41) || (sbdt_def.ID == 0x42) || (sbdt_def.ID == 0x43))
    {

        sensitivity = 0.98; //mg/LSB

        accel_x = (data[0] + (data[1] << 8));
        accel_y = (data[2] + (data[3] << 8));
        accel_z = (data[4] + (data[5] << 8));

        if (sbdt_def.ID == 0x40 || sbdt_def.ID == 0x41) {
            test = twos_complement(accel_x, 16) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);
            strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_X_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x40 || sbdt_def.ID == 0x42) {
            test = twos_complement(accel_y, 16) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x42) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            } strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Y_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x40 || sbdt_def.ID == 0x43) {
            test = twos_complement(accel_z, 16) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x43) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            }
            else strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Z_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }
    }

    else if (sbdt_def.ID == 0x44) /* FXLS8974_VECM_4g */
    {
        // 2 bytes
        sensitivity = 1.95; //mg/LSB
        vecm = (data[0] + (data[1] << 8));

        test = twos_complement(vecm, 12) * sensitivity;
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, VECTOR_MAGNITUDE_UNIT);  //"mGVectM"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID == 0x45) || (sbdt_def.ID == 0x46) || (sbdt_def.ID == 0x47) || (sbdt_def.ID == 0x48))
    {

        sensitivity = 1.95; //mg/LSB

        accel_x = (data[0] + (data[1] << 8));
        accel_y = (data[2] + (data[3] << 8));
        accel_z = (data[4] + (data[5] << 8));

        if (sbdt_def.ID == 0x45 || sbdt_def.ID == 0x46) {
            test = twos_complement(accel_x, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);
            strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_X_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x45 || sbdt_def.ID == 0x47) {
            test = twos_complement(accel_y, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x47) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            } strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Y_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x45 || sbdt_def.ID == 0x48) {
            test = twos_complement(accel_z, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x48) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            }
            else strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Z_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }
    }

    else if (sbdt_def.ID == 0x49) /* FXLS8974_VECM_8g */
    {
        // 2 bytes
        sensitivity = 3.91; //mg/LSB
        vecm = (data[0] + (data[1] << 8));

        test = twos_complement(vecm, 12) * sensitivity;
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, VECTOR_MAGNITUDE_UNIT);  //"mGVectM"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID == 0x4A) || (sbdt_def.ID == 0x4B) || (sbdt_def.ID == 0x4C) || (sbdt_def.ID == 0x4D))
    {
        /* FXLS8974_XYZ_8g */
        sensitivity = 3.91; //mg/LSB

        accel_x = (data[0] + (data[1] << 8));
        accel_y = (data[2] + (data[3] << 8));
        accel_z = (data[4] + (data[5] << 8));

        if (sbdt_def.ID == 0x4A || sbdt_def.ID == 0x4B) {
            test = twos_complement(accel_x, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);
            strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_X_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x4A || sbdt_def.ID == 0x4C) {
            test = twos_complement(accel_y, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x4C) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            } strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Y_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x4A || sbdt_def.ID == 0x4D) {
            test = twos_complement(accel_z, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x4D) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            }
            else strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Z_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }
    }

    else if (sbdt_def.ID == 0x4E) /* FXLS8974_VECM_16g */
    {
        // 2 bytes
        sensitivity = 7.81; //mg/LSB
        vecm = (data[0] + (data[1] << 8));

        test = twos_complement(vecm, 12) * sensitivity;
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, VECTOR_MAGNITUDE_UNIT);  //"mGVectM"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* FXLS8974_XYZ_16g */
    else if ((sbdt_def.ID == 0x4F) || (sbdt_def.ID == 0x50) || (sbdt_def.ID == 0x51) || (sbdt_def.ID == 0x52))
    {
        /* FXLS8974_XYZ_16g */
        sensitivity = 7.81; //mg/LSB

        accel_x = (data[0] + (data[1] << 8));
        accel_y = (data[2] + (data[3] << 8));
        accel_z = (data[4] + (data[5] << 8));

        if (sbdt_def.ID == 0x4F || sbdt_def.ID == 0x50) {
            test = twos_complement(accel_x, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);
            strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_X_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x4F || sbdt_def.ID == 0x51) {
            test = twos_complement(accel_y, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x51) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            } strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Y_AXIS_UNIT);
           
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

        if (sbdt_def.ID == 0x4F || sbdt_def.ID == 0x52) {
            test = twos_complement(accel_z, 12) * sensitivity;
            snprintf(temp, sizeof(temp), "%.0f", test);

            if (sbdt_def.ID == 0x52) {
                strcpy(decoded, temp); // start char array in case of SBDT = 0x42 
            }
            else strcat(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
            strcat(decoded, ACCEL_Z_AXIS_UNIT);
            
            strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }
    }

    else if (sbdt_def.ID == 0x53) /* FXLS8974_PROD_REV */
    {
        // 1 byte
        prod_rev = data[0];

        snprintf(temp, sizeof(temp), "%u", prod_rev);
        strcpy(decoded, FXLS8974_PROD_REV);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if (sbdt_def.ID == 0x54) /* FXLS8974_WHO_AM_I */
    {
        // 1 byte
        who_am_i = data[0];

        snprintf(temp, sizeof(temp), "%u", who_am_i);
        strcpy(decoded, FXLS8974_WHO_AM_I);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if (sbdt_def.ID == 0x55) /* FXLS8974_WHO_AM_I */
    {
        // 1 byte
        orient_status = data[0];

        snprintf(temp, sizeof(temp), "%u", orient_status);
        strcpy(decoded, FXLS8974_ORIENT_STATUS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcpy(decoded, temp); /* makes sure dest array is clean and copy temp content. */

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID == 0x56) || (sbdt_def.ID == 0x57) || (sbdt_def.ID == 0x58) || (sbdt_def.ID == 0x59))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

    

}

/* *******************************************************************************************************
 *                                  COMBO 4DOF SBDT ALGO                                                 *
 ******************************************************************************************************* */
void combo_4dof_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];
    uint16_t gyro;
    uint16_t accel;
    uint8_t count, dev_stat;
    uint16_t temperature;
    float test;


    if (sbdt_def.ID == 0x5A) /* 4DOF_COUNT */
    {
        // 1 bytes
        count = data[0]; /* An 8 bit roll over counter */

        snprintf(temp, sizeof(temp), "%u", count);
        strcpy(decoded, COMBO_4DOF_COUNT);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
        strcat(decoded, PRINT_SPACE_CHAR); //add space separator
    }

    /* 4DOF_DEVSTAT0, _DEVSTAT1, _DEVSTAT2, _DEVSTAT3 */
    else if ((sbdt_def.ID == 0x5B) || (sbdt_def.ID == 0x5C) || (sbdt_def.ID == 0x5D) || (sbdt_def.ID == 0x5E))
    {
        // 1 bytes
        dev_stat = data[0];

        snprintf(temp, sizeof(temp), "0x%X", dev_stat);
        if (sbdt_def.ID == 0x5B) strcpy(decoded, COMBO_DOF_DEVSTAT0);
        if (sbdt_def.ID == 0x5C) strcpy(decoded, COMBO_DOF_DEVSTAT1);
        if (sbdt_def.ID == 0x5D) strcpy(decoded, COMBO_DOF_DEVSTAT2);
        if (sbdt_def.ID == 0x5E) strcpy(decoded, COMBO_DOF_DEVSTAT3);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
        strcat(decoded, PRINT_SPACE_CHAR); //add space separator

    }

    /* 4DOF_TEMPERATURE - BIG ENDIAN */
    else if (sbdt_def.ID == 0x5F)
    {
        // 2 bytes
        temperature = ((data[0] << 8) & 0xFF00) + data[1];

        /* DegC = (Tlsb - T25)/Tsense + 25 = (TLSB - 23040)/256 + 25 (Big Endian) */
        temperature = (temperature - T25) / (TSENSE + ROOM);

        snprintf(temp, sizeof(temp), "%u", temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcpy(decoded, COMBO_TEMPERATURE);

    }

    /* 4DOF_GYRO_X_125DPS */
    else if ((sbdt_def.ID == 0x60) || (sbdt_def.ID == 0x61) || (sbdt_def.ID == 0x62))
    {
        /* DOF_GYRO_X_125DPS */
        sensitivity = 262.14; /* 16 bit, 2's compliment, scaled at 262.14 LSB/DPS (Big Endian) */

        // 2bytes
        gyro = (data[0] << 8) + data[1];

        test = twos_complement(gyro, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp); 
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x60) strcat(decoded, COMBO_GYRO_X_UNIT);
        if (sbdt_def.ID == 0x61) strcat(decoded, COMBO_GYRO_Y_UNIT);
        if (sbdt_def.ID == 0x62) strcat(decoded, COMBO_GYRO_Z_UNIT);
            
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 4DOF_GYRO_X_350DPS */
    else if ((sbdt_def.ID == 0x63) || (sbdt_def.ID == 0x64) || (sbdt_def.ID == 0x65))
    {
        /* 4DOF_GYRO_X_350DPS */
        sensitivity = 65.534; /* 16 bit, 2's compliment, scaled at 65.534 LSB/DPS (Big Endian) */

        // 2bytes
        gyro = (data[0] << 8) + data[1];

        test = twos_complement(gyro, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x63) strcat(decoded, COMBO_GYRO_X_UNIT);
        if (sbdt_def.ID == 0x64) strcat(decoded, COMBO_GYRO_Y_UNIT);
        if (sbdt_def.ID == 0x65) strcat(decoded, COMBO_GYRO_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 4DOF_ACCEL_X_1.5g */
    else if ((sbdt_def.ID == 0x66) || (sbdt_def.ID == 0x67) || (sbdt_def.ID == 0x68))
    {
        /* 4DOF_ACCEL_X_1.5g */
        sensitivity = 21834.66; /* 16 bit, 2's compliment, scaled at 21834.66 LSB/g (Big Endian) */

        // 2bytes
        accel = (data[0] << 8) + data[1];

        test = (twos_complement(accel, 16) / sensitivity) * 1000;  //mG
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x66) strcat(decoded, COMBO_ACCEL_X_UNIT);
        if (sbdt_def.ID == 0x67) strcat(decoded, COMBO_ACCEL_Y_UNIT);
        if (sbdt_def.ID == 0x68) strcat(decoded, COMBO_ACCEL_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 4DOF_ACCEL_X_24.0g */
    else if ((sbdt_def.ID == 0x69) || (sbdt_def.ID == 0x6A) || (sbdt_def.ID == 0x6B))
    {
        /* 4DOF_ACCEL_X_24.0g */
        sensitivity = 1367.337; /* 16 bit, 2's compliment, scaled at 1367.337 LSB/g (Big Endian) */

        // 2bytes
        accel = (data[0] << 8) + data[1];

        test = (twos_complement(accel, 16) / sensitivity) * 1000;  //mG
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x69) strcat(decoded, COMBO_ACCEL_X_UNIT);
        if (sbdt_def.ID == 0x6A) strcat(decoded, COMBO_ACCEL_Y_UNIT);
        if (sbdt_def.ID == 0x6B) strcat(decoded, COMBO_ACCEL_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    else if ((sbdt_def.ID == 0x6C) || (sbdt_def.ID == 0x6D) || (sbdt_def.ID == 0x6E) || (sbdt_def.ID == 0x6F))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

}

/* *******************************************************************************************************
 *                                  COMBO 6DOF SBDT ALGO                                                 *
 ******************************************************************************************************* */
void combo_6dof_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];

    uint16_t gyro;
    uint16_t accel;
    uint16_t count; /* 2 bytes for count on 6DOF */
    uint16_t dev_stat_sum, dev_stat_det, sensor_stat;
    uint16_t temperature;
    float test;

    if (sbdt_def.ID == 0x70) /* 6DOF_COUNT */
    {
        // 2 bytes
        count = ((data[0]<<8) & 0xFF00 ) + data[1]; /* An 16 bit roll over counter */

        snprintf(temp, sizeof(temp), "%u", count);
        strcpy(decoded, COMBO_6DOF_COUNT);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_DEVSTAT_SUM */
    else if (sbdt_def.ID == 0x71)
    {
        // 2 bytes
        dev_stat_sum = ((data[0] << 8) & 0xFF00) + data[1]; /* 6DOF Device Status SUM */

        snprintf(temp, sizeof(temp), "0x%X", dev_stat_sum);
        strcpy(decoded, COMBO_6DOF_DEVSTAT_SUM);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_DEVSTAT_DET */
    else if (sbdt_def.ID == 0x72)
    {
        // 2 bytes
        dev_stat_det = ((data[0] << 8) & 0xFF00) + data[1]; /* 6DOF Device Status DET */

        snprintf(temp, sizeof(temp), "0x%X", dev_stat_det);
        strcpy(decoded, COMBO_6DOF_DEVSTAT_DET);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_ACC01STAT */
    else if (sbdt_def.ID == 0x73)
    {
        // 2 bytes
        sensor_stat = ((data[0] << 8) & 0xFF00) + data[1]; /* 6DOF Device Status DET */

        snprintf(temp, sizeof(temp), "0x%X", sensor_stat);
        strcpy(decoded, COMBO_6DOF_ACC01STAT);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_ACC2ARC0STAT */
    else if (sbdt_def.ID == 0x74)
    {
        // 2 bytes
        sensor_stat = ((data[0] << 8) & 0xFF00) + data[1]; /* 6DOF Device Status DET */

        snprintf(temp, sizeof(temp), "0x%X", sensor_stat);
        strcpy(decoded, COMBO_6DOF_ACC2ARC0STAT);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_ARC12STAT */
    else if (sbdt_def.ID == 0x75)
    {
        // 2 bytes
        sensor_stat = ((data[0] << 8) & 0xFF00) + data[1]; /* 6DOF Device Status DET */

        snprintf(temp, sizeof(temp), "0x%X", sensor_stat);
        strcpy(decoded, COMBO_6DOF_ARC12STAT);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
    }

    /* 6DOF_TEMPERATURE - BIG ENDIAN */
    else if (sbdt_def.ID == 0x76)
    {
        // 2 bytes
        temperature = ((data[0] << 8) & 0xFF00) + data[1];

        /* DegC = (Tlsb - T25)/Tsense + 25 = (TLSB - 23040)/256 + 25 (Big Endian) */
        temperature = (temperature - T25) / (TSENSE + ROOM);

        snprintf(temp, sizeof(temp), "%u", temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcpy(decoded, COMBO_TEMPERATURE);

    }

    /* 6DOF_GYRO_X_125DPS */
    else if ((sbdt_def.ID == 0x77) || (sbdt_def.ID == 0x78) || (sbdt_def.ID == 0x79))
    {
        /* DOF_GYRO_X_125DPS */
        sensitivity = 262.14; /* 16 bit, 2's compliment, scaled at 262.14 LSB/DPS (Big Endian) */

        // 2bytes
        gyro = (data[0] << 8) + data[1];

        test = twos_complement(gyro, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x77) strcat(decoded, COMBO_GYRO_X_UNIT);
        if (sbdt_def.ID == 0x78) strcat(decoded, COMBO_GYRO_Y_UNIT);
        if (sbdt_def.ID == 0x79) strcat(decoded, COMBO_GYRO_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 6DOF_GYRO_X_350DPS */
    else if ((sbdt_def.ID == 0x7A) || (sbdt_def.ID == 0x7B) || (sbdt_def.ID == 0x7C))
    {
        /* 4DOF_GYRO_X_350DPS */
        sensitivity = 65.534; /* 16 bit, 2's compliment, scaled at 65.534 LSB/DPS (Big Endian) */

        // 2bytes
        gyro = (data[0] << 8) + data[1];

        test = twos_complement(gyro, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x7A) strcat(decoded, COMBO_GYRO_X_UNIT);
        if (sbdt_def.ID == 0x7B) strcat(decoded, COMBO_GYRO_Y_UNIT);
        if (sbdt_def.ID == 0x7C) strcat(decoded, COMBO_GYRO_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 6DOF_ACCEL_X_1.5g */
    else if ((sbdt_def.ID == 0x7D) || (sbdt_def.ID == 0x7E) || (sbdt_def.ID == 0x7F))
    {
        /* 4DOF_ACCEL_X_1.5g */
        sensitivity = 21834.66; /* 16 bit, 2's compliment, scaled at 21834.66 LSB/g (Big Endian) */

        // 2bytes
        accel = (data[0] << 8) + data[1];

        test = (twos_complement(accel, 16) / sensitivity) * 1000;  //mG
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x7D) strcat(decoded, COMBO_ACCEL_X_UNIT);
        if (sbdt_def.ID == 0x7E) strcat(decoded, COMBO_ACCEL_Y_UNIT);
        if (sbdt_def.ID == 0x7F) strcat(decoded, COMBO_ACCEL_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* 6DOF_ACCEL_X_6.0g */
    else if ((sbdt_def.ID == 0x80) || (sbdt_def.ID == 0x81) || (sbdt_def.ID == 0x82))
    {
        /* 4DOF_ACCEL_X_6.0g */
        sensitivity = 5458.665; /* 16 bit, 2's compliment, scaled at 5458.665 LSB/g (Big Endian) */

        // 2bytes
        accel = (data[0] << 8) + data[1];

        test = (twos_complement(accel, 16) / sensitivity) * 1000;  //mG
        snprintf(temp, sizeof(temp), "%.0f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x80) strcat(decoded, COMBO_ACCEL_X_UNIT);
        if (sbdt_def.ID == 0x81) strcat(decoded, COMBO_ACCEL_Y_UNIT);
        if (sbdt_def.ID == 0x82) strcat(decoded, COMBO_ACCEL_Z_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    else if ((sbdt_def.ID == 0x83) || (sbdt_def.ID == 0x84) || (sbdt_def.ID == 0x85))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

}

/* *******************************************************************************************************
 *                                  NMH1000 SBDT ALGO                                                    *
 ******************************************************************************************************* */
void nmh1000_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];

    uint8_t out_m_reg;
    float magnetic_field_s;
    bool pin_state = false;
    uint8_t who_am_i;
    uint8_t status;

    if (sbdt_def.ID == 0x86) /* NMH100_STATUS */
    {
        // 1 byte
        status = data[0]; /* Bit 7 of the STATUS register reflects the state of OUT pin */        

        snprintf(temp, sizeof(temp), "0x%X", status);
        strcpy(decoded, NMH1000_STATUS);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"

        if (data[0] & 0x80) {
            pin_state = true;
            strcat(decoded, NMH1000_PIN_HIGH);  //"int_status"
        }
        else {
            pin_state = false;
            strcat(decoded, NMH1000_PIN_LOW);  //"int_status"
        }

    }

    /* NMH1000_OUT_M_REG (register 0x03) */
    else if (sbdt_def.ID == 0x87)
    {
        sensitivity = 1.75;

        // 1 byte
        out_m_reg = data[0]; /* Bits 7:2 of the OUT_M_REG register, Right shift 2 places then scale at 1.75G/LSB */
        magnetic_field_s = (out_m_reg) * sensitivity;

        snprintf(temp, sizeof(temp), "%.1f", magnetic_field_s);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NMH1000_MAGNETIC_UNIT);
        
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "

    }

    /* NMH1000_WHO_AM_I (register 0x06) */
    else if (sbdt_def.ID == 0x88)
    {
        // 2 bytes
        who_am_i = ((data[0] << 8) & 0xFF00) + data[1]; /* Magnetic Who Am I */

        snprintf(temp, sizeof(temp), "0x%X", who_am_i);
        strcpy(decoded, NMH1000_MAGNETIC_WHO_AM_I);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, temp);  //who_am_i
    }

    else if ((sbdt_def.ID == 0x89) || (sbdt_def.ID == 0x8A) || (sbdt_def.ID == 0x8B) || (sbdt_def.ID == 0x8C))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

    (void)pin_state;

}

/* *******************************************************************************************************
 *                                  MPL3115 SBDT ALGO                                                    *
 ******************************************************************************************************* */
void mpl3115_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];

    float test;
    uint32_t pressure;
    uint32_t altitude;
    uint8_t temperature;
    uint8_t fractional;
    bool pin_state = false;
    uint8_t who_am_i;
    uint8_t int_source;
    uint8_t status;

    if (sbdt_def.ID == 0x8D) /* FXPQ3115_STATUS */
    {
        // 1 byte
        status = data[0]; /* Bit 7 of the STATUS register reflects the state of OUT pin */
        (void)status;
        /*
        snprintf(temp, sizeof(temp), "0x%X", status);
        strcpy(decoded, NMH1000_STATUS);
        strcat(decoded, SPACE_CHAR);  //"Insert space char "
        strcat(decoded, temp);  //"int_status"
        */
    }

    /* FXPQ3115_PRESSURE */
    else if ((sbdt_def.ID == 0x8E) || (sbdt_def.ID == 0x8F))
    {
        /* FXPQ3115_PRESSURE & FXPQ3115_PRESSURE DELTA */
        sensitivity = 1; 

        // 3 bytes
        /* 20 bit, unsigned, Q18.2 (see data sheet for details) MSB, CSB, LSB order */
        // Absolute pressure sensor.
        pressure = ((data[0] << 16) + (data[1] << 8) + data[2]) >> 6; //integer
        fractional = (data[2] >> 4) & 0x03;

        test = pressure;
        if (fractional & 0x2) { test += 0.5000; }  // Add fractional part to pressure
        if (fractional & 0x1) { test += 0.2500; }  // Add fractional part to pressure

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x8E) strcat(decoded, MPL3115_ABS_PRESSURE_UNIT);
        if (sbdt_def.ID == 0x8F) strcat(decoded, MPL3115_ABS_PRESSURE_DELTA_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* FXPQ3115_ALTITUDE */
    else if ((sbdt_def.ID == 0x90) || (sbdt_def.ID == 0x91))
    {
        /* FXPQ3115_ALTITUDE & FXPQ3115_ALTITUDE DELTA */
        sensitivity = 1;

        // 3 bytes
        /* 20 bit, signed, Q16.4 (see data sheet for detals) MSB, CSB, LSB order */
        /* Altitude Range �32768.9375 */
        altitude = (data[0] << 8) + data[1]; //integer
        fractional = data[2] >> 4;

        test = altitude;
        if (fractional & 0x8) { test += 0.5000; }  // Add fractional part to pressure
        if (fractional & 0x4) { test += 0.2500; }  // Add fractional part to pressure
        if (fractional & 0x2) { test += 0.1250; }  // Add fractional part to pressure
        if (fractional & 0x1) { test += 0.0625; }  // Add fractional part to pressure

        snprintf(temp, sizeof(temp), "%.3f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x90) strcat(decoded, MPL3115_ABS_ALTITUDE_UNIT);
        if (sbdt_def.ID == 0x91) strcat(decoded, MPL3115_ABS_ALTITUDE_DELTA_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* FXPQ3115_TEMPERATURE */
    else if ((sbdt_def.ID == 0x92) || (sbdt_def.ID == 0x93))
    {
        /* FXPQ3115_TEMPERATURE & FXPQ3115_TEMPERATURE DELTA */
        sensitivity = 1;

        // 2 bytes
        /* 12 bit, signed, Q8.4 (see data sheet for details) MSB, LSB order */
        /* Altitude Range �128.9375 */
        temperature = data[0]; //integer
        fractional = data[1] >> 4;

        test = temperature;
        if (fractional & 0x8) { test += 0.5000; }  // Add fractional part to pressure
        if (fractional & 0x4) { test += 0.2500; }  // Add fractional part to pressure
        if (fractional & 0x2) { test += 0.1250; }  // Add fractional part to pressure
        if (fractional & 0x1) { test += 0.0625; }  // Add fractional part to pressure

        snprintf(temp, sizeof(temp), "%.3f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

        if (sbdt_def.ID == 0x92) strcat(decoded, MPL3115_ABS_TEMPERATURE_UNIT);
        if (sbdt_def.ID == 0x93) strcat(decoded, MPL3115_ABS_TEMPERATURE_DELTA_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* FXPQ3115_WHO_AM_I */
    else if (sbdt_def.ID == 0x94)
    {
        // 1 byte
        /* Bits 7:0 of the WHO_AM_I register (presented raw, in HEX), TBD, find part number table for "Who Am I" codes� */
        who_am_i = data[0]; /* FXPQ3115 Who Am I */

        snprintf(temp, sizeof(temp), "0x%X", who_am_i);
        strcpy(decoded, MPL3115_WHO_AM_I);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, temp);  //who_am_i
        strcat(decoded, PRINT_SPACE_CHAR);  //added separator
    }

    /* FXPQ3115_INT_SOURCE */
    else if (sbdt_def.ID == 0x95)
    {
        // 1 byte
        /* (add text string for every interrupt source active, e.g. SRC_TCHG, SRC_PCHG, etc�) */
        int_source = data[0]; /* FXPQ3115 Int Source */

        snprintf(temp, sizeof(temp), "0x%X", int_source);
        strcpy(decoded, MPL3115_INT_SOURCE);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, temp);  //who_am_i
        strcat(decoded, PRINT_SPACE_CHAR);  //added separator
        }

    else if ((sbdt_def.ID == 0x96) || (sbdt_def.ID == 0x97) || (sbdt_def.ID == 0x98) || (sbdt_def.ID == 0x99))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

    (void)pin_state;
    (void)sensitivity;
}


/* *******************************************************************************************************
 *                                  IN100 SBDT ALGO                                                    *
 ******************************************************************************************************* */
void in100_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    char temp[50];
    char temp1[4];

    float test;
    uint16_t temperature;
    uint8_t vcc;
    uint8_t gpio_status;
    uint16_t one_wire_count;
    uint16_t gpio_edge_count;
    uint16_t adc;
    uint32_t time_stamp;
    uint32_t adv_events;
    uint32_t product_id;
    uint32_t dev_addressMSB;
    uint32_t dev_addressLSB;

    /* IN100_VCC */
    if (sbdt_def.ID == 0x9A) 
    {
        // 1 byte
        vcc = data[0]; /* Divide by 32 to get Battery Voltage (Example : 0x6F = 111 --> 111/32 = 3.47 V) */
        test = (float)vcc / 32; /* Volts */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, IN100_VCC_UNIT);  //"int_status"
        
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* IN100_TEMPERATURE */
    else if (sbdt_def.ID == 0x9B)
    {
        // 2 bytes
        /* Divide by 100 to get Temperature (Example:  0x08EC = 2284 --> 2284 / 100 = 22.84 �C), Little Endian */
        temperature = (data[1] << 8) + data[0];

        test = (float)temperature / 100;

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, TEMPERATURE_DEGC);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_TEMPERATURE */
    else if (sbdt_def.ID == 0x9C)
    {
        // 2 bytes
        /* unsigned 16 bit value */
        one_wire_count = (data[0] << 8) + data[1];

        snprintf(temp, sizeof(temp), "%u", one_wire_count);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_COUNT);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_GPIO_STATUS */
    else if (sbdt_def.ID == 0x9D)
    {
        // 1 byte
        gpio_status = data[0];

        intToBinary((uint32_t)gpio_status, temp, 8);
        //_itoa(gpio_status, temp, 2);

        //snprintf(temp, sizeof(temp), "%b", gpio_status);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_GPIO_STATUS);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_GPIO_EDGE_COUNT */
    else if (sbdt_def.ID == 0x9E)
    {
        // 3 byte
        gpio_edge_count = (data[0]<<16) + (data[1] << 8) + data[2];

        snprintf(temp, sizeof(temp), "%u", gpio_edge_count);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_GPIO_EDGES);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_ADC_CH0, IN100_ADC_CH1, IN100_ADC_CH2, IN100_ADC_CH3 */
    else if ((sbdt_def.ID == 0x9F) || (sbdt_def.ID == 0xA0) || (sbdt_def.ID == 0xA1) || (sbdt_def.ID == 0xA2))
    {
        // 2 byte
        adc = (data[0] << 8) + data[1];

        snprintf(temp, sizeof(temp), "%u", adc);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        if (sbdt_def.ID == 0x9F) strcat(decoded, IN100_ADC_CH0);
        if (sbdt_def.ID == 0xA0) strcat(decoded, IN100_ADC_CH1);
        if (sbdt_def.ID == 0xA1) strcat(decoded, IN100_ADC_CH2);
        if (sbdt_def.ID == 0xA2) strcat(decoded, IN100_ADC_CH3);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }
    
    /* IN100_TIME_STAMP_0, IN100_TIME_STAMP_1 */
    else if ((sbdt_def.ID == 0xA3) || (sbdt_def.ID == 0xA4) )
    {
        // 4 byte
        /* the units of this 32 bit timer are 100mS / count, present as Seconds */
        time_stamp = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

 
        if (sbdt_def.ID == 0xA3) 
        { 
            time_stamp /= 10; /* seconds */
            snprintf(temp, sizeof(temp), "%u", time_stamp);
            strcpy(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
            strcat(decoded, IN100_TIME_STAMP_0); 

        }

        else if (sbdt_def.ID == 0xA4) 
        {
            snprintf(temp, sizeof(temp), "%u", time_stamp);
            strcpy(decoded, temp);
            strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
            strcat(decoded, IN100_TIME_STAMP_1);
        }


        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_ADV_COUNT */
    else if (sbdt_def.ID == 0xA5)
    {
        // 4 byte
        /* this 32 bit counter increments with each advertising event(per advertising set) */
        adv_events = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

        snprintf(temp, sizeof(temp), "%u", adv_events);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_ADV_COUNT);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }
    
    /* IN100_CUSTOMER_PRODUCT_ID */
    else if (sbdt_def.ID == 0xA6)
    {
        // 4 byte
        /* this 32 bit counter increments with each advertising event(per advertising set) */
        product_id = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

        snprintf(temp, sizeof(temp), "0x%X", product_id);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_CUSTOMER_PRODUCT_ID);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    /* IN100_CUSTOMER_PRODUCT_ID */
    else if (sbdt_def.ID == 0xA7)
    {
        /* Present as 6 byte hex number (MSB left, LSB right) */
        dev_addressMSB = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
        dev_addressLSB = (data[4] << 8) + data[5];

        snprintf(temp, sizeof(temp), "0x%X", dev_addressMSB);
        snprintf(temp1, sizeof(temp1), "%x", dev_addressLSB);
        strcpy(decoded, temp);
        strcpy(decoded, temp1);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, IN100_BLUETOOTH_DEVICE_ADDRESS);

        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */

    }

    else if ((sbdt_def.ID == 0xA8) || (sbdt_def.ID == 0xA9) || (sbdt_def.ID == 0xAA) || (sbdt_def.ID == 0xAB))
    {
        strcpy(decoded, SBDT_RESERVED);
    }
}

/* *******************************************************************************************************
 *                                  NTM88 SBDT ALGO                                                    *
 ******************************************************************************************************* */
void ntm88_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];
    float test;
    uint32_t uuid;
    uint8_t derivative_pn;
    uint8_t ntm_fw_ver;
    uint32_t ntm_hw_ver;
    uint8_t tire_location;
    uint16_t ntm_pressure;
    uint16_t ntm_adc;
    uint16_t ntm_voltage;
    uint8_t ntm_temperature;
    uint16_t ntm_value;
    uint16_t ntm_accel;
    uint8_t offset_step;
    
    /* NTM_UUID */
    if (sbdt_def.ID == 0xAC)
    {
        // 4 byte
        /* Factory assigned 4 Byte UUID */
        uuid = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

        snprintf(temp, sizeof(temp), "0x%X", uuid);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NTM_UUID);  //"int_status"

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_DERIVATIVE_PART_NUMBER */
    else if (sbdt_def.ID == 0xAD)
    {
        // 1 byte
        /* Factory assigned 1 byte derivative part number */
        derivative_pn = data[0];

        snprintf(temp, sizeof(temp), "0x%X", derivative_pn);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NTM_DERIVATIVE_PART_NUMBER);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_FIRMWARE_VERSION */
    else if (sbdt_def.ID == 0xAE)
    {
        // 1 byte
        /* NTM88 FIRMWARE version */
        ntm_fw_ver = data[0];

        snprintf(temp, sizeof(temp), "0x%X", ntm_fw_ver);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NTM_FIRMWARE_VERSION);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_HARDWARE_VERSION */
    else if (sbdt_def.ID == 0xAF)
    {
        // 3 byte
        /* NTM88 FIRMWARE version */
        ntm_hw_ver = (data[0]<<16) + (data[1]<<8) + data[2];

        snprintf(temp, sizeof(temp), "0x%X", ntm_hw_ver);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NTM_HARDWARE_VERSION);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_TIRE_LOCATION */
    else if (sbdt_def.ID == 0xB0)
    {
        // 1 byte
        /* 0x01 --> Front Left, 0x02 --> Front Right, 0x03 --> Rear Right, 0x04 --> Rear Left, all other codes undefined */
        tire_location = data[0];

        if (tire_location == 0x01) strcpy(decoded, NTM_TIRE_LOCATION_FRONT_LEFT);
        else if (tire_location == 0x02) strcpy(decoded, NTM_TIRE_LOCATION_FRONT_RIGHT);
        else if (tire_location == 0x03) strcpy(decoded, NTM_TIRE_LOCATION_REAR_RIGHT);
        else if (tire_location == 0x03) strcpy(decoded, NTM_TIRE_LOCATION_REAR_LEFT);
        else strcpy(decoded, NTM_TIRE_LOCATION_UNDEFINED);        

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_Pressure_kPa (compensated) */
    else if (sbdt_def.ID == 0xB1)
    {
        // 2 byte
        /* P kPa = (0.824 kPa / LSB � PCODE) + 88.353 kPa */
        /* Pressure range: +90 to +930 kPa */
        ntm_pressure = (data[0] << 8) + data[1];

        test = (float)ntm_pressure * 0.824 + 88.353;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_PRESSURE_KPA_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_Pressure_PSI */
    else if (sbdt_def.ID == 0xB2)
    {
        // 1 byte
        /* 8 bit unsigned integer, Range: 13 to 135 PSI */
        ntm_pressure = data[0];

        snprintf(temp, sizeof(temp), "%u", ntm_pressure);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_PRESSURE_PSI_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_AD3, NTM_AD4 */
    else if ((sbdt_def.ID == 0xB3) || (sbdt_def.ID == 0xB4))
    {
        // 2 byte
        /* 16 bit unsigned integer */
        ntm_adc = (data[0]<<8) + data[1];

        snprintf(temp, sizeof(temp), "%u", ntm_adc);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ADC_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ADC_VREF */
    else if (sbdt_def.ID == 0xB5)
    {
        // 2 byte
        /* 16 bit unsigned integer, ADC Vref Voltage in mV, Range: 0 to 65.535V */
        ntm_adc = ((data[0] << 8) + data[1]);
        test = ntm_adc / 1000; //conversion to Volts

        snprintf(temp, sizeof(temp), "%.3f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ADC_VREF);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_VOLTAGE (compensated) */
    else if (sbdt_def.ID == 0xB6)
    {
        // 1 byte
        /* V = (0.01 V / LSB � VCODE) + 1.22 V, Range: +1.8 to 3.6 V */
        
        ntm_voltage = data[0];
        test = (ntm_voltage * 0.01) + 1.22; //conversion to Volts

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_VOLTAGE_COMP);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_TEMPERATURE (compensated) */
    else if (sbdt_def.ID == 0xB7)
    {
        // 1 byte
        /* T �C = (1 �C / LSB � TCODE) � 55 �C. Range: -50 to +150 �C */

        ntm_temperature = data[0] - 55; //conversion to degC;

        snprintf(temp, sizeof(temp), "%u", ntm_temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_TEMPERATURE_COMP);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_X */
    else if (sbdt_def.ID == 0xB8)
    {
        // 2 byte
        /* 16 bit, 2's compliment, scaled 10 LSB/g. Range: -500 to +500 */
        sensitivity = 10;

        ntm_accel = (data[0]<<8) + data[1]; //accel data

        test = twos_complement(ntm_accel, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ACCEL_X_AXIS_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_X_90g, NTM_X_400g, NTM_X_520g, NTM_X_400g_r2 */
    else if ((sbdt_def.ID == 0xB9) || (sbdt_def.ID == 0xBA) || (sbdt_def.ID == 0xBB) || (sbdt_def.ID == 0xBC))
    {
        // 2 byte
        ntm_accel = (data[0] << 8) + data[1]; //accel data

        offset_step = (ntm_accel >> 12) & 0xF;  // MSB 4 bits.
        ntm_accel = ntm_accel & 0x3FF;          // Removing offset step bits from ntm_accel (keeping 10 bits)

        if (sbdt_def.ID == 0xB9) {
            /* Bit [9:0] A g's = (0.020 g/LSB � ACODE) � 10.039 g Bit [15:12] Offset Step */
            sensitivity = 0.020;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 10.039;  // converted to g's
        }

        else if (sbdt_def.ID == 0xBA) {
            /* Bit [9:0] A g's = (0.088 g/LSB � ACODE) � 45.176 g, Bit [15:12] Offset Step */
            sensitivity = 0.088;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 45.176;
        }

        else if (sbdt_def.ID == 0xBB) {
            /* Bit [9:0] A g's = (0.102 g/LSB � ACODE) � 52.204 g, Bit [15:12] Offset Step */
            sensitivity = 0.102;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 52.204;
        }

        else if (sbdt_def.ID == 0xBC) {
            /* Bit [9:0] A g's = (0.294 g/LSB � ACODE) � 150.59 g, Bit [15:12] Offset Step */
            sensitivity = 0.294;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 150.59;
        }

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ACCEL_X_AXIS_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_Z */
    else if (sbdt_def.ID == 0xBD)
    {
        // 2 byte
        /* 16 bit, 2's compliment, scaled 10 LSB/g, Range: -500 to +500 */
        sensitivity = 10;

        ntm_accel = (data[0] << 8) + data[1]; //accel data

        test = twos_complement(ntm_accel, 16) / sensitivity;
        snprintf(temp, sizeof(temp), "%.1f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ACCEL_Z_AXIS_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_Z_90g, NTM_Z_400g, NTM_Z_550g */
    if ((sbdt_def.ID == 0xBE) || (sbdt_def.ID == 0xBF) || (sbdt_def.ID == 0xC0))
    {
        // 2 byte
        ntm_accel = (data[0] << 8) + data[1]; //accel data

        offset_step = (ntm_accel >> 12) & 0xF;  // MSB 4 bits.
        ntm_accel = ntm_accel & 0x3FF;          // Removing offset step bits from ntm_accel (keeping 10 bits)

        if (sbdt_def.ID == 0xBE) {
            /* Bit [9:0] A g's = (0.020 g/LSB � ACODE) � 10.039 g, Bit [15:12] Offset Step */
            sensitivity = 0.020;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 10.039;  // converted to g's
        }

        else if (sbdt_def.ID == 0xBF) {
            /* Bit [9:0] A g's = (0.088 g/LSB � ACODE) � 45.176 g, Bit [15:12] Offset Step */
            sensitivity = 0.088;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 45.176;
        }

        else if (sbdt_def.ID == 0xC0) {
            /* Bit [9:0] A g's = (0.343 g/LSB � ACODE) � 175.686 g, Bit [15:12] Offset Step */
            sensitivity = 0.343;
            test = (twos_complement(ntm_accel, 10) * sensitivity) - 175.686;
        }

        //TODO: process offset step
        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ACCEL_Z_AXIS_UNIT);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_SYSTEM_FAULT_MSG */
    else if (sbdt_def.ID == 0xC1)
    {
        // 0 byte
        strcpy(decoded, NTM_SYSTEM_FAULT_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_SYSTEM_FAULT_HISTORY_MSG */
    else if (sbdt_def.ID == 0xC2)
    {
        // 0 byte
        strcpy(decoded, NTM_SYSTEM_FAULT_HISTORY_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ROTATION_PERIOD */
    else if (sbdt_def.ID == 0xC3)
    {
        // 2 byte
        /* unsigned 16 bit value */
        ntm_value = (data[0] << 8) + data[1]; 

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ROTATION_PERIOD);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ROTATION_CW_MSG */
    else if (sbdt_def.ID == 0xC4)
    {
        // 0 byte
        strcpy(decoded, NTM_ROTATION_CW_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ROTATION_CCW_MSG */
    else if (sbdt_def.ID == 0xC5)
    {
        // 0 byte
        strcpy(decoded, NTM_ROTATION_CCW_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ROTATION_COUNT_ROLLOVER_MSG */
    else if (sbdt_def.ID == 0xC6)
    {
        // 0 byte
        strcpy(decoded, NTM_ROTATION_COUNT_ROLLOVER_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_ROTATION_COUNTS_MSG */
    else if (sbdt_def.ID == 0xC7)
    {
        // 4 byte
        /* unsigned 32 bit value */
        ntm_value = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3]; 

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_ROTATION_COUNTS_MSG);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_CONTACT_PATCH_mS */
    else if (sbdt_def.ID == 0xC8)
    {
        // 2 byte
        /* unsigned 16 bit value */
        ntm_value = (data[0] << 8) + data[1];

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_CONTACT_PATCH_mS);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_CONTACT_PATCH_DEGREES */
    else if (sbdt_def.ID == 0xC9)
    {
        // 2 byte
        /* unsigned 16 bit value */
        ntm_value = (data[0] << 8) + data[1];

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_CONTACT_PATCH_DEGREES);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_TREAD_DEPTH */
    else if (sbdt_def.ID == 0xCA)
    {
        // 1 byte
        ntm_value = data[0];

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_TREAD_DEPTH);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_TIRE_LOAD */
    else if (sbdt_def.ID == 0xCB)
    {
        // 2 byte
        ntm_value = (data[0]<<8) + data[1];

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_TIRE_LOAD);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_SLIP_ANGLE */
    else if (sbdt_def.ID == 0xCC)
    {
        // 2 byte
        ntm_value = (data[0] << 8) + data[1];

        snprintf(temp, sizeof(temp), "%u", ntm_value);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  /* "Insert space char " */
        strcat(decoded, NTM_SLIP_ANGLE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_RAPID_DECOMPRESSION_MSG */
    else if (sbdt_def.ID == 0xCD)
    {
        // 0 byte
        strcpy(decoded, NTM_RAPID_DECOMPRESSION_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_SHOCK_DETECTED_IN_X_MSG */
    else if (sbdt_def.ID == 0xCE)
    {
        // 0 byte
        strcpy(decoded, NTM_SHOCK_DETECTED_IN_X_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_SHOCK_DETECTED_IN_Z_MSG */
    else if (sbdt_def.ID == 0xCF)
    {
        // 0 byte
        strcpy(decoded, NTM_SHOCK_DETECTED_IN_Z_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NTM_DELAMINATION_WARNING_MSG */
    else if (sbdt_def.ID == 0xD0)
    {
        // 0 byte
        strcpy(decoded, NTM_DELAMINATION_WARNING_MSG);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID == 0xD1) || (sbdt_def.ID == 0xD2) || (sbdt_def.ID == 0xD3) ||
        (sbdt_def.ID == 0xD4) || (sbdt_def.ID == 0xD5))
    {
        strcpy(decoded, SBDT_RESERVED);
    }

    (void)offset_step;
}

/* *******************************************************************************************************
 *                                  NTM88 REFLASH SBDT ALGO                                              *
 ******************************************************************************************************* */
void ntm88_reflash_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{
    /* RELFASH_ACK_ENTER_BOOT_MODE */
    if (sbdt_def.ID == 0xD6)
    {
        // 6 bytes
        /* Reflash master expecting 4 bytes of NTM/NBP UUID plus a 2 byte packet counter */

        strcpy(decoded, RELFASH_ACK_ENTER_BOOT_MODE);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* RELFASH_ACK_VERIFY_COMMUNICATION */
    if (sbdt_def.ID == 0xD7)
    {
        // 2 bytes
        /* Reflash master expecting 2 byte packet counter */

        strcpy(decoded, RELFASH_ACK_VERIFY_COMMUNICATION);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* REFLASH_ACK_READ_MEMORY */
    if (sbdt_def.ID == 0xD8)
    {
        // 6 to 21 bytes
        /* Reflash master expecting 2 bytes memory address, 1 byte number of bytes, 
           between 1 and 16 bytes of data, 2 byte packet counter */

        strcpy(decoded, REFLASH_ACK_READ_MEMORY);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* REFLASH_ACK_ERASE_MEMORY */
    if (sbdt_def.ID == 0xD9)
    {
        // 5 bytes
        /* Reflash master is expecting 2 bytes memory address, 
           1 byte number of pages, 2 byte packet counter */

        strcpy(decoded, REFLASH_ACK_ERASE_MEMORY);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* REFLASH_ACK_ERASE_MEMORY */
    if (sbdt_def.ID == 0xDA)
    {
        // 5 bytes
        /* Reflash master is expecting 2 bytes memory address,
           1 byte number of bytes, 2 byte packet counter */

        strcpy(decoded, REFLASH_ACK_ERASE_MEMORY);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* REFLASH_ACK_RETURN_TO_APP_MODE */
    if (sbdt_def.ID == 0xDB)
    {
        // 2 bytes
        /* Reflash master expecting 2 byte packet counter */

        strcpy(decoded, REFLASH_ACK_RETURN_TO_APP_MODE);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }


    else if ((sbdt_def.ID == 0xDC) || (sbdt_def.ID == 0xDD) || (sbdt_def.ID == 0xDE) || (sbdt_def.ID == 0xDF))
    {
        strcpy(decoded, SBDT_RESERVED);
    }
}

/* *******************************************************************************************************
 *                                  NBP8 SBDT ALGO                                                    *
 ******************************************************************************************************* */
void nbp8_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    float sensitivity;
    char temp[50];
    float test;
    uint32_t uuid;
    uint8_t derivative_pn;
    uint8_t nbp_fw_ver;
    uint8_t nbp_hw_ver;
    uint8_t nbp_status;
    uint8_t nbp_voltage;
    uint16_t nbp_pressure;
    uint16_t nbp_temperature;
    uint16_t nbp_accel;

    /* NBP_UUID */
    if (sbdt_def.ID == 0xE0)
    {
        // 4 byte
        /* Factory assigned 4 Byte UUID */
        uuid = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];

        snprintf(temp, sizeof(temp), "%u", uuid);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_UUID);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_DERIVATIVE_PART_NUMBER */
    else if (sbdt_def.ID == 0xE1)
    {
        // 1 byte
        /* Factory assigned 1 byte derivative part number */
        derivative_pn = data[0];

        snprintf(temp, sizeof(temp), "0x%x", derivative_pn);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_DERIVATIVE_PART_NUMBER);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_FIRMWARE_VERSION */
    else if (sbdt_def.ID == 0xE2)
    {
        // 1 byte
        /* NBP FIRMWARE version */
        nbp_fw_ver = data[0];

        snprintf(temp, sizeof(temp), "0x%x", nbp_fw_ver);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_FIRMWARE_VERSION);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_HARDWARE_VERSION */
    else if (sbdt_def.ID == 0xE3)
    {
        // 3 byte
        /* NBP HARDWARE version */
        nbp_hw_ver = (data[0] << 16) + (data[1] << 8) + data[2];

        snprintf(temp, sizeof(temp), "0x%X", nbp_hw_ver);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_HARDWARE_VERSION);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_STATUS */
    else if (sbdt_def.ID == 0xE4)
    {
        // 1 byte
        /* NBP Status of the latest executions (@0x0055) */
        nbp_status = data[0];

        snprintf(temp, sizeof(temp), "0x%X", nbp_status);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_STATUS);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_SENSTATUS */
    else if (sbdt_def.ID == 0xE5)
    {
        // 1 byte
        /* NBP Sensor Status (@0x0056) */
        nbp_status = data[0];

        snprintf(temp, sizeof(temp), "0x%X", nbp_status);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_SENSTATUS);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_VOLTAGE (compensated) */
    else if (sbdt_def.ID == 0xE6)
    {
        // 1 byte
        sensitivity = 0.01;
        nbp_voltage = data[0]; /* V = (0.01 V / LSB � VCODE) + 1.22 V */

        test = nbp_voltage * sensitivity + 1.22;

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_VOLTAGE_COMP);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_PRESSURE_kPa (compensated) */
    else if (sbdt_def.ID == 0xE7)
    {
        // 2 byte
        sensitivity = 0.206;

        /* P kPa = (0.206 kPa / LSB � PCODE) + 39.6 kPa. Range: +40 kPa to 250 kPa */
        nbp_pressure = (data[0]<<8) + data[1];
        test = nbp_pressure * sensitivity + 39.6; /* Pressure in kPa */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_PRESSURE_kPa_COMP);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        }

    /* NBP_TEMPERATURE (compensated) */
    else if (sbdt_def.ID == 0xE8)
    {
        // 1 byte
        sensitivity = 1;

        /* T �C = (1 �C / LSB � TCODE) � 55 �C. Range: -50 to +150 �C */
        nbp_temperature = data[0];
        nbp_temperature = nbp_temperature * sensitivity -55; /* Temperature in degC */

        snprintf(temp, sizeof(temp), "%u", nbp_temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_TEMPERATURE_COMP);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_PRESSURE_kPa_AVERAGE */
    else if (sbdt_def.ID == 0xE9)
    {
        // 2 byte
        sensitivity = 0.206;

        /* P kPa = (0.206 kPa / LSB � PCODE) + 39.6 kPa, window averaged over the last 30 seconds. Range: +40 kPa to 250 kPa */
        nbp_pressure = (data[0] << 8) + data[1];
        test = nbp_pressure * sensitivity + 39.6; /* Pressure in kPa */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_PRESSURE_kPa_AVERAGE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_PRESSURE_kPa_AVERAGE */
    else if (sbdt_def.ID == 0xE9)
    {
        // 2 byte
        sensitivity = 0.206;

        /* P kPa = (0.206 kPa / LSB � PCODE) + 39.6 kPa, window averaged over the last 30 seconds. Range: +40 kPa to 250 kPa */
        nbp_pressure = (data[0] << 8) + data[1];
        test = nbp_pressure * sensitivity + 39.6; /* Pressure in kPa */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_PRESSURE_kPa_AVERAGE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
     }

    /* NBP_TEMPERATURE_AVERAGE */
    else if (sbdt_def.ID == 0xEA)
    {
        // 1 byte
        sensitivity = 1;

        /* T �C = (1 �C / LSB � TCODE) � 55 �C, window averaged over the last 30 seconds. Range: -50 to +150 �C */
        nbp_temperature = data[0];
        nbp_temperature = nbp_temperature * sensitivity -55; /* Temperature in degC */

        snprintf(temp, sizeof(temp), "%u", nbp_temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_TEMPERATURE_AVERAGE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_PRESSURE_CHANGE_RATE */
    else if (sbdt_def.ID == 0xEB)
    {
        // 2 byte
        sensitivity = 0.206;

        /* P kPa = (0.206 kPa / LSB � PCODE) + 39.6 kPa / second. Range: +40 kPa to 250 kPa */
        nbp_pressure = (data[0] << 8) + data[1];
        test = nbp_pressure * sensitivity + 39.6; /* Pressure in kPa/s */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_PRESSURE_CHANGE_RATE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_TEMPERATURE_CHANGE_RATE */
    else if (sbdt_def.ID == 0xEC)
    {
        // 1 byte
        sensitivity = 1;

        /* T �C = (1 �C / LSB � TCODE) � 55 �C / second. Range: -50 to +150 �C */
        nbp_temperature = data[0];
        nbp_temperature = nbp_temperature * sensitivity -55; /* Temperature in degC/s */

        snprintf(temp, sizeof(temp), "%u", nbp_temperature);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_TEMPERATURE_CHANGE_RATE);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_ACCELERATION_X */
    else if (sbdt_def.ID == 0xED)
    {
        // 2 byte
        sensitivity = 0.02;

        /* "Bit [9:0] A g's = (0.020 g/LSB � ACODE) � 10.039 g Bit [15:12] Offset Step". Range: -80 g to +90 g */
        nbp_accel = (data[0]<<8) + data[1];
        test = nbp_accel * sensitivity - 10.039; /* Accel in g's */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_ACCELERATION_X);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_ACCELERATION_Z */
    else if (sbdt_def.ID == 0xEE)
    {
        // 2 byte
        sensitivity = 0.02;

        /* "Bit [9:0] A g's = (0.020 g/LSB � ACODE) � 10.039 g Bit [15:12] Offset Step". Range: -80 g to +90 g */
        nbp_accel = (data[0] << 8) + data[1];
        test = nbp_accel * sensitivity - 10.039; /* Accel in g's */

        snprintf(temp, sizeof(temp), "%.2f", test);
        strcpy(decoded, temp);
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
        strcat(decoded, NBP_ACCELERATION_Z);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_VENT_OPEN_MSG */
    if (sbdt_def.ID == 0xEF)
    {
        strcpy(decoded, NBP_VENT_OPEN_MSG);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* NBP_VENT_OPEN_HISTORY_MSG */
    if (sbdt_def.ID == 0xF0)
    {
        strcpy(decoded, NBP_VENT_OPEN_HISTORY_MSG);  /* SBDT string */
        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if ((sbdt_def.ID >= 0xF1) && (sbdt_def.ID <= 0xFA))
    {
        strcpy(decoded, SBDT_RESERVED);
    }
}

/* *******************************************************************************************************
 *                                  PAGING SBDT ALGO                                                     *
 ******************************************************************************************************* */
void paging_algo(uint8_t* data, char* decoded, sbdt_def_t sbdt_def)
{

    /* Common variables per algo */
    uint8_t paging;
    char temp[50];

    /* This points to Page 1 definitions�(not yet defined, not yet supported) */
    if (sbdt_def.ID == 0xFB)
    {
        // 1 byte
        paging = data[0];

        snprintf(temp, sizeof(temp), "%u", paging);
        strcpy(decoded, PAGE_1_PREFIX);  

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* This points to Page 2 definitions�(not yet defined, not yet supported) */
    if (sbdt_def.ID == 0xFC)
    {
        // 1 byte
        paging = data[0];

        snprintf(temp, sizeof(temp), "%u", paging);
        strcpy(decoded, PAGE_2_PREFIX);  

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* This points to Page 3 definitions�(not yet defined, not yet supported) */
    if (sbdt_def.ID == 0xFD)
    {
        // 1 byte
        paging = data[0];

        snprintf(temp, sizeof(temp), "%u", paging);
        strcpy(decoded, PAGE_3_PREFIX); 

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    /* This points to Page 4 definitions�(not yet defined, not yet supported) */
    if (sbdt_def.ID == 0xFE)
    {
        // 1 byte
        paging = data[0];

        snprintf(temp, sizeof(temp), "%u", paging);
        strcpy(decoded, PAGE_4_PREFIX);

        strcat(decoded, PRINT_SPACE_CHAR);  //"Insert space char "
    }

    else if (sbdt_def.ID == 0xFF)
    {
        strcpy(decoded, SBDT_INVALID);
    }
}


void intToBinary(uint32_t num, char *str, uint8_t bits)
{
    uint8_t i;
    char bit_str[32] = {0};
    bits--;

    for (i = 0; i <= bits; i++) {
        uint8_t bit = (num >> (bits - i)) & 1;
        //if (i % 4 == 0)
            //bit_str
        bit_str[i] = bit + 0x30;

    }

    bit_str[i] = '\0';  /* End of String character */
    strcpy(str, bit_str);

}

int32_t twos_complement(uint32_t value, uint8_t bit_width)
{
    uint32_t neg_threshold;
    uint32_t max;

    max = 1 << bit_width;

    neg_threshold = (max / 2) - 1;

    if (value > neg_threshold) { /* Negative number */
        value = value - max; /* Invert result */
    }

    else
    {
        ;
    }

    return value;
}
