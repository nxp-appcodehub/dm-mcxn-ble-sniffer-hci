/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef ADV_APP_H_
#define ADV_APP_H_


#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "string.h"
#include <stdint.h>
#include "sbdt.h"


// Event Type Definitions (Bluetooth Spec Vol 4, Part E)
#define ADV_IND          0x00
#define ADV_DIRECT_IND   0x01
#define ADV_SCAN_IND     0x02
#define ADV_NONCONN_IND  0x03
#define SCAN_RSP         0x04

// Address Type Definitions
#define PUBLIC_ADDRESS   0x00
#define RANDOM_ADDRESS   0x01

// Advertisement Data Types (from Bluetooth Spec)
#define ADV_TYPE_FLAGS            0x01
#define ADV_TYPE_16_UUID_PART     0x02
#define ADV_TYPE_16_UUID_COMPLETE 0x03
#define ADV_TYPE_32_UUID_PART     0x04
#define ADV_TYPE_32_UUID_COMPLETE 0x05
#define ADV_TYPE_128_UUID_PART          0x06
#define ADV_TYPE_128_UUID_COMPLETE      0x07
#define ADV_TYPE_SHORT_NAME       0x08
#define ADV_TYPE_COMPLETE_NAME    0x09
#define ADV_TYPE_TX_POWER_LEVEL   0x0A
#define ADV_TYPE_CLASS_OF_DEVICE  0x0D
#define ADV_TYPE_SIMPLE_PAIRING_HASH_C  0x0E
#define ADV_TYPE_SIMPLE_PAIRING_RANDOMIZER_R  0x0F
#define ADV_TYPE_DEVICE_ID        0x10
#define ADV_TYPE_SECURITY_MANAGER_OOB_FLAGS  0x12
#define ADV_TYPE_SLAVE_CONN_RANGE 0x14
#define ADV_TYPE_SERVICE_DATA_16  0x16
#define ADV_TYPE_PUBLIC_TARGET    0x17
#define ADV_TYPE_RANDOM_TARGET    0x18
#define ADV_TYPE_APPEARANCE             0x19
#define ADV_TYPE_ADV_INTERVAL     0x1A
#define ADV_TYPE_BLUETOOTH_ADDR   0x1B
#define ADV_TYPE_LE_ROLE          0x1C
#define ADV_TYPE_SIMPLE_PAIRING_HASH_C_256 0x1D
#define ADV_TYPE_SIMPLE_PAIRING_RANDOMIZER_R_256 0x1E
#define ADV_TYPE_SERVICE_DATA_32  0x20
#define ADV_TYPE_SERVICE_DATA_128 0x21
#define ADV_TYPE_LE_SECURE_CONN_CONFIRM 0x22
#define ADV_TYPE_LE_SECURE_CONN_RANDOM  0x23
#define ADV_TYPE_URI                    0x24
#define ADV_TYPE_INDOOR_POSITIONING     0x25
#define ADV_TYPE_TRANSPORT_DISCOVERY 0x26
#define ADV_TYPE_LE_FEATURES      0x27
#define ADV_TYPE_CHANNEL_MAP      0x28
#define ADV_TYPE_MESH_PB_ADV      0x29
#define ADV_TYPE_MESH_MESSAGE           0x2A
#define ADV_TYPE_MESH_BEACON            0x2B
#define ADV_TYPE_3D_INFORMATION_DATA    0x2D
#define ADV_TYPE_MANUFACTURER     0xFF


// Function to parse HCI LE Advertising Report
void parse_hci_advertising_report(uint8_t* buffer, uint8_t size, HCI_LE_Frame_t *hci_le_frame);

// Function to decode Advertisement Data
void decode_advertisement_data(HCI_LE_Advertising_Report* adv_report);

#endif /* ADV_APP_H_ */

