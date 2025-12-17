/*
 * Copyright 2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "adv_app.h"


//sbdt integration
extern sbdt_def_t sbdt_list[257];
ble_payload_t sbdt_decoded;
char final_string[256] = { 0 };


// Function to decode Advertisement Data
//void decode_advertisement_data(uint8_t* data, uint8_t length) {
void decode_advertisement_data(HCI_LE_Advertising_Report* adv_report) {
	uint8_t offset = 0;

    uint8_t* data = adv_report->data;
    uint8_t length = adv_report->data_length;

    while (offset < length) {
        uint8_t adv_len = data[offset++];
        uint8_t adv_type = data[offset++];
        //printf("      ADV_TYPE: 0x%02X, LEN:%d - ", adv_type, adv_len - 1);

        switch (adv_type) {
        case ADV_TYPE_FLAGS:
        //printf("FLAGS: 0x%02X\n", data[offset]);
            break;

        case ADV_TYPE_16_UUID_PART:
        case ADV_TYPE_16_UUID_COMPLETE:
        //printf("16-bit UUIDs: ");
            for (uint8_t i = 0; i < adv_len - 1; i += 2)
                printf("[0x%02X%02X] ", data[offset + i], data[offset + i + 1]);
            printf("\n");
            break;

        case ADV_TYPE_32_UUID_PART:
        case ADV_TYPE_32_UUID_COMPLETE:
            printf("32-bit UUIDs: ");
            for (uint8_t i = 0; i < adv_len - 1; i += 4)
                printf("[0x%02X%02X%02X%02X] ", data[offset + i], data[offset + i + 1], data[offset + i + 2], data[offset + i + 3]);
            printf("\n");
            break;

        case ADV_TYPE_128_UUID_PART:
        case ADV_TYPE_128_UUID_COMPLETE:
            printf("128-bit UUID: ");
            for (uint8_t i = 0; i < adv_len - 1; i++)
                printf("%02X", data[offset + i]);
            printf("\n");
            break;

        case ADV_TYPE_SHORT_NAME:
        case ADV_TYPE_COMPLETE_NAME:
            printf("Device Name: ");
            adv_report->ADV_Data.beacon_name_len = adv_len - 1;

            for (uint8_t i = 0; i < adv_len - 1; i++) {
                printf("%c", data[offset + i]);
                adv_report->ADV_Data.beacon_name[i] = data[offset + i];
            }
            printf("\n");

            break;

        case ADV_TYPE_TX_POWER_LEVEL:
            printf("TX Power Level: %d dBm\n", (int8_t)data[offset]);
            adv_report->ADV_Data.beacon_TX_Power = (int8_t)data[offset];

            break;

        case ADV_TYPE_APPEARANCE:
            printf("Appearance: 0x%02X%02X\n", data[offset], data[offset + 1]);
            break;

        case ADV_TYPE_SERVICE_DATA_16:
        case ADV_TYPE_SERVICE_DATA_32:
        case ADV_TYPE_SERVICE_DATA_128:
            printf("Service Data: UUID: ");
            for (uint8_t i = 0; i < adv_len - 1; i++)
                printf("0x%02X ", data[offset + i]);
            printf("\n");
            break;

        case ADV_TYPE_LE_SECURE_CONN_CONFIRM:
        case ADV_TYPE_LE_SECURE_CONN_RANDOM:
            printf("LE Secure Connections: ");
            for (uint8_t i = 0; i < adv_len - 1; i++)
                printf("0x%02X ", data[offset + i]);
            printf("\n");
            break;

        case ADV_TYPE_URI:
            printf("URI: ");
            for (uint8_t i = 0; i < adv_len - 1; i++)
                printf("%c", data[offset + i]);
            printf("\n");
            break;

        case ADV_TYPE_MANUFACTURER:
            printf("Manufacturer Specific Data: ");
            adv_report->ADV_Data.mfr_data_len = adv_len - 1;

            for (uint8_t i = 0; i < adv_len - 1; i++) {
                printf("0x%02X ", data[offset + i]);
                adv_report->ADV_Data.mfr_data[i] = data[offset + i];
            }
            printf("\n");

            //is there SBDT present in the frame?
            adv_report->ADV_Data.mfr_id = adv_report->ADV_Data.mfr_data[0] << 8 | adv_report->ADV_Data.mfr_data[1];
            adv_report->ADV_Data.payload_ver = adv_report->ADV_Data.mfr_data[2];

            //check if the Manufacturer ID is 0x2500 (NXP Semiconductors) and if
            //Sensor SBDT is being used.
            if (adv_report->ADV_Data.mfr_id == 0x2500) {
                if (adv_report->ADV_Data.payload_ver == NXP_SENSOR_SBDT_V1) {
                    adv_report->ADV_Data.NXP_SBDT_Sensor = true;
                }
                else {
                    adv_report->ADV_Data.NXP_SBDT_Sensor = false;
                    //error - unknown payload version.
                    printf("[err] unknown payload version");
                }
            }
            else {
                adv_report->ADV_Data.NXP_SBDT_Sensor = false;
                adv_report->ADV_Data.payload_ver = 0; //payload version forced to zero as the device is not NXP.
            }

            break;

        default:
            printf("Unknown ADV TYPE\n");
            break;
        }

        offset += adv_len - 1;
    }
}


// Function to parse HCI LE Advertising Report
void parse_hci_advertising_report(uint8_t* buffer, uint8_t size, HCI_LE_Frame_t *hci_le_frame)
{
    uint8_t offset = 0;

    if (size < 3 || buffer[1] != 0x3E)
    {
    	//printf("Not an HCI_LE_Advertising_Report event.\n");
        hci_le_frame->err_code = NOT_HCI_LE_ADV_REPORT;
        return;
    }

    hci_le_frame->sync = buffer[offset++];
    hci_le_frame->event_code = buffer[offset++];
    hci_le_frame->param_length = buffer[offset++];
    hci_le_frame->subevent_code = buffer[offset++];
    hci_le_frame->num_reports = buffer[offset++];

    uint8_t reports = hci_le_frame->num_reports;
    for (uint8_t idx = 0; idx < reports; idx++) {
        //HCI_LE_Advertising_Report report;
        hci_le_frame->adv_report[idx].event_type = buffer[offset++];
        hci_le_frame->adv_report[idx].address_type = buffer[offset++];

        for (uint8_t i = 0; i < 6; i++) {
            hci_le_frame->adv_report[idx].bd_addr[i] = buffer[offset++];
        }

        hci_le_frame->adv_report[idx].data_length = buffer[offset++];
        for (uint8_t i = 0; i < hci_le_frame->adv_report[idx].data_length && i < MAX_ADV_DATA_LENGTH; i++) {
            hci_le_frame->adv_report[idx].data[i] = buffer[offset++];
        }

        hci_le_frame->adv_report[idx].rssi = (int8_t)buffer[offset++]; // RSSI is signed

        // Decode Advertisement Data
        decode_advertisement_data(&hci_le_frame->adv_report[idx]);

        bool sbdt_detected = hci_le_frame->adv_report[idx].ADV_Data.NXP_SBDT_Sensor;
        if (sbdt_detected) // Decode manufacturer data
        {
            /* Clean the data structure before filling it out. */
            memset(&sbdt_decoded, 0, sizeof(sbdt_decoded));
            memset(final_string, 0, sizeof(final_string));

            decode_mfr_data(&hci_le_frame->adv_report[idx], &sbdt_decoded, final_string);

            sbdt_detected = false;
        }
    }
}


