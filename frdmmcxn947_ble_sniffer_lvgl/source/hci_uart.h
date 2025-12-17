/*
 * Copyright 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef HCI_UART_H_
#define HCI_UART_H_


#include <stdint.h>
#include <stdbool.h>

/*! @brief Ring buffer size (Unit: Byte). */
#define DEMO_RING_BUFFER_SIZE 16
#define MCXW_RING_BUFFER_SIZE 250
#define MCXW_RING_TEMP_BUFFER_SIZE MCXW_RING_BUFFER_SIZE / 2
#define MCXW_STR_BUFFER_SIZE MCXW_RING_BUFFER_SIZE * 4
#define MCXW_EVENT_BUFFER_SIZE MCXW_RING_BUFFER_SIZE
#define MCXW_UART_BUFFER 2
#define INT_TO_CHAR 48
#define CHAR_TO_INT -48
#define MOVING_AVERAGE_ENABLE 1 /* Computes moving average over the last 10 samples captured */

typedef int32_t status_t;

typedef enum _sign_of_string_t
{
	positive,
	negative
} sign_of_string_t;

typedef struct _sensor_updates_t
{
	bool update_hci_data;
} sensor_updates_t;

//Accelerometer data
typedef struct _fxls8971_data_t
{
	int16_t x_axis_mg;
	int16_t y_axis_mg;
	int16_t z_axis_mg;
	int16_t v_mag_mg;
	int8_t temperature;
	uint8_t status;
} fxls8971_data_t;


typedef struct {
	uint8_t hci_data[100];
} hci_frame_t;


typedef struct{
	uint8_t index[10];
	hci_frame_t hci_frame[10]; //10 frames per capture (TODO: check).
	uint8_t size[10];
	uint8_t events;
	uint8_t remaining_bytes;
	bool append_bytes;
} hci_event_idx_t;


typedef enum {
    HCI_PACKET_COMMAND = 0x01,         // Command Packet
    HCI_PACKET_ASYNC_DATA = 0x02,      // Asynchronous Data Packet
    HCI_PACKET_SYNC_DATA = 0x03,       // Synchronous Data Packet
    HCI_PACKET_EVENT = 0x04,           // Event Packet
    HCI_PACKET_EXT_COMMAND = 0x09      // Extended Command Packet
} HCI_PacketType_t;


typedef enum {
	first_mcxn_buffer = 0,
	second_mcxn_buffer = 1,
	append_new_data = 2
} buf_order_t;


/********************************************************************************************
	@brief : This function convert integer to string
	@param : value   -> Integer value to convert
	@param : string  -> Buffer pointer to save string number
	@param : int_len -> String length, if is more than number need is filled with '0'
	@return: Return sign of number (Not put '-' in string)
*********************************************************************************************/
sign_of_string_t           int_to_string(int32_t value, uint8_t* string, uint8_t int_len);
// ------------------------------------------------------------------------------------------

/********************************************************************************************
	@brief : This function convert string to integer.
	@param : buffer -> String to convert, support negative number "-00050" or "-50" or "50"
	@param : size   -> Size of string
	@return: Integer number
*********************************************************************************************/
int32_t						string_to_int(uint8_t buffer[], uint8_t size);
// ------------------------------------------------------------------------------------------

/********************************************************************************************
	@brief : This function is for lvgl, if some value is updated this returns true
	@return: True if some value is updated, false if not
*********************************************************************************************/
bool						sensor_updates_screen();


// ------------------------------------------------------------------------------------------

/********************************************************************************************
	@brief : Function used for initializing the accel. FXLS8971
	@return: None
*********************************************************************************************/
status_t 					init_accel(void);


void HCI_Send_Commands(void);


bool get_MCXW_Data(void);

/********************************************************************************************
	@brief : Periodic function used for update all values, called for "other" task in main
	@return: None
*********************************************************************************************/
void 						update_values(void);
// ------------------------------------------------------------------------------------------

void get_hci_data(hci_event_idx_t* hci);
void process_hci_data(hci_event_idx_t* hci, char *str);
void get_hci_data1(char* destBuffer, size_t maxSize);


//initialize the MCXW UART port
void initMCXW_UART(void);

extern volatile uint32_t debug_NO_UART_data;

#endif /* HCI_UART_H_ */

