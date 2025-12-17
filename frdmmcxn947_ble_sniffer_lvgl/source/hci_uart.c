/*
 * Copyright 2024 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_debug_console.h"
#include "hci_uart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "fsl_lpuart.h"
#include "board.h"
#include "stdio.h"
#include "lvgl.h"


/*******************************************************************************
 * Definitions
 ******************************************************************************/
//MCXW236B interface
#define MCXW_LPUART            LPUART5
#define MCXW_LPUART_CLK_FREQ   CLOCK_GetLPFlexCommClkFreq(5u)
#define MCXW_LPUART_IRQn       LP_FLEXCOMM5_IRQn
#define MCXW_LPUART_IRQHandler LP_FLEXCOMM5_IRQHandler


/*! @brief Ring buffer to save received data. */

// Define HCI Commands
const uint8_t HCI_Reset[] = {0x01, 0x03, 0x0C, 0x00};
const uint8_t HCI_SetEventMask[] = {0x01, 0x01, 0x0C, 0x08, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x7F};
const uint8_t HCI_LE_SetEventMask[] = {0x01, 0x01, 0x20, 0x08, 0xFF, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
const uint8_t HCI_LE_SetScanParameters[] = {0x01, 0x0B, 0x20, 0x07, 0x01, 0xA0, 0x00, 0xA0, 0x00, 0x00, 0x00};
const uint8_t HCI_LE_SetScanEnable[] = {0x01, 0x0C, 0x20, 0x02, 0x01, 0x00}; //filter disabled


// Array to store commands and their sizes
const uint8_t *HCI_Commands[] = {
    HCI_Reset,
    HCI_SetEventMask,
    HCI_LE_SetEventMask,
    HCI_LE_SetScanParameters,
    HCI_LE_SetScanEnable
};

size_t HCI_CommandSizes[] = {
    sizeof(HCI_Reset),
    sizeof(HCI_SetEventMask),
    sizeof(HCI_LE_SetEventMask),
    sizeof(HCI_LE_SetScanParameters),
    sizeof(HCI_LE_SetScanEnable)
};




buf_order_t buf_seq = first_mcxn_buffer;


typedef enum {
	HCI_Command_Response,
	HCI_Advertising_Data
} expected_type_t;



expected_type_t expected_type = HCI_Command_Response;


volatile static uint8_t  g_control_interface_counter   = 0;
volatile static uint16_t g_rpm                        = 0;


volatile static uint32_t g_previous_timer_value        = 0;
volatile static bool     g_performance_times_available = false;
volatile static bool     g_sensors_updated             = false;
volatile static sensor_updates_t g_sensors_state       = {true};

volatile uint32_t debug_NO_UART_data = 0;

/*******************************************************************************
 * Variables
 ******************************************************************************/


/*
  Ring buffer for data input and output, in this example, input data are saved
  to ring buffer in IRQ handler. The main function polls the ring buffer status,
  if there are new data, then send them out.
  Ring buffer full: (((rxIndex + 1) % DEMO_RING_BUFFER_SIZE) == txIndex)
  Ring buffer empty: (rxIndex == txIndex)
*/
volatile uint8_t demoRingBuffer[DEMO_RING_BUFFER_SIZE];
volatile uint8_t mcxwRingBuffer1[MCXW_RING_BUFFER_SIZE];
volatile uint8_t mcxwRingBuffer2[MCXW_RING_BUFFER_SIZE];
//volatile uint8_t collectorBuffer[MCXW_RING_BUFFER_SIZE + MCXW_RING_BUFFER_SIZE / 2]; //TODO review
volatile uint8_t collectorBuffer[MCXW_RING_BUFFER_SIZE *2]; //TODO review
volatile uint8_t mcxwTempBuf[MCXW_RING_TEMP_BUFFER_SIZE];
volatile uint8_t *activeBuffer = mcxwRingBuffer1;
volatile uint8_t *processingBuffer = mcxwRingBuffer2;


volatile uint16_t txIndex = 0; /* Index of the data to send out. */
volatile uint16_t rxIndex = 0; /* Index of the memory to save new arrived data. */

volatile uint16_t wtxIndex = 0; /* Index of the data to send out. */
volatile uint8_t wrxIndex = 0; /* Index of the memory to save new arrived data. */
bool g_command = false;
volatile bool bufferReady = false;  // Flag to indicate a full buffer


//TODO review
uint8_t g_tipString[] =
    "Lpuart functional API interrupt example\r\nBoard receives characters then sends them out\r\nNow please input:\r\n";
    //LPUART_WriteBlocking(DEMO_LPUART, g_CMDString, sizeof(g_CMDString) / sizeof(g_CMDString[0]));

uint8_t g_mcxwString[] = "AA55";
uint8_t g_CMDString[] = "Command Received\r\n";


bool print_data = false;


// SendHCICommands(MCXW_LPUART);
uint8_t counter = 0;
uint8_t count =0;
bool printOK = false;
uint16_t buf_counter=0;



hci_event_idx_t hci_event;// = {.index = {0}, .header = {0}, .size = {0}};
hci_event_idx_t hci_processing;// = {.index = {0}, .header = {0}, .size = {0}};
uint8_t append_size = 0;
uint8_t last_event;
uint32_t last_time = 0;

char printBuffer[256] = {0};
char tempBuffer[256] = {0};

volatile uint8_t IRQ_counter100 = 0;



//------------------------------------------------------

void MCXW_LPUART_IRQHandler(void)
{
    /* If new data arrived. */
    if ((kLPUART_RxDataRegFullFlag)&LPUART_GetStatusFlags(MCXW_LPUART))
    {
        activeBuffer[wrxIndex++] = LPUART_ReadByte(MCXW_LPUART);; //fill buffer with data and increment.
		if (wrxIndex >= MCXW_RING_BUFFER_SIZE){

	        // Swap buffers instantly
	        uint8_t *temp = (uint8_t *)activeBuffer;
	        activeBuffer = processingBuffer;
	        processingBuffer = temp;

			wrxIndex = 0;
			bufferReady = true;
			IRQ_counter100++;
		}
    }
    SDK_ISR_EXIT_BARRIER;
}


/********************************************************************************************
	@brief : This function is for lvgl, if some value is updated this returns true
	@return: True if some value is updated, false if not
*********************************************************************************************/
bool sensor_updates_screen()
{
	bool sensors_updated = g_sensors_updated;
	g_sensors_updated = false;

	return sensors_updated;
}
// ------------------------------------------------------------------------------------------



/********************************************************************************************
	@brief : Here get accelerometer values (mikroe board)
	@return: struct with both accelerometer values
*********************************************************************************************/
void get_hci_data(hci_event_idx_t* hci)
{
	memcpy(hci, &hci_processing, sizeof(hci_event_idx_t));
}


void process_hci_data(hci_event_idx_t* hci, char *str)
{
	char bufHCI[MCXW_EVENT_BUFFER_SIZE];
	uint8_t events;
	uint8_t bufferIndex = 0;
	char fmt[] = "%X ";

	uint8_t idx = 0;
	events = hci->events;
	while (events != 0)
	{
		//PRINTF("\r\n\r\nbuf: %i, index: %i--> ", buf_counter, hci->index[idx]);
		uint8_t start = 0;
		uint8_t end = hci->size[idx] + 3; //0x04, 0x3E, SIZE

		bufferIndex = 0;
		memset(bufHCI, 0, sizeof(bufHCI));
		for (uint8_t i = start; i < end; i++)
		{
			bufferIndex += snprintf(bufHCI + bufferIndex, MCXW_EVENT_BUFFER_SIZE - bufferIndex, fmt,
					hci->hci_frame[idx].hci_data[i]);
		}

		strncat(str, " [LE Meta Events]\n", sizeof(" [LE Meta Events]\n"));
		strncat(str, bufHCI, strlen(bufHCI));
		strncat(str, "\n\n", 2);

		events--;
		idx++;
	}

}


/********************************************************************************************
	@brief : Here get accelerometer values (mikroe board)
	@return: struct with both accelerometer values
*********************************************************************************************/
void get_hci_data1(char* destBuffer, size_t maxSize)
{
	size_t actualSize = strlen(tempBuffer) + 1; // +1 for the null terminator

    // Ensure we don't exceed the provided maxSize
    if (actualSize > maxSize) {
        actualSize = maxSize - 1; // Leave space for null terminator
    }

    // Copy data safely
	strncpy(destBuffer, tempBuffer, actualSize);
	destBuffer[actualSize] = '\0'; // Ensure null termination

}


void HCI_Send_Commands(void)
{
    /* Send data only when LPUART TX register is empty and ring buffer has data to send out. */

    	//HCI_Reset
		demoRingBuffer[0] = 'A';
    	if (demoRingBuffer[0] == 'A'){
    		LPUART_WriteBlocking(MCXW_LPUART, HCI_Commands[0], HCI_CommandSizes[0]);
    		//SendHCICommands(MCXW_LPUART);

    		print_data = true;
    		expected_type = HCI_Command_Response;
    		get_MCXW_Data();

    	}

    	vTaskDelay(20);

    	//    HCI_SetEventMask,
    	demoRingBuffer[0] = 'B';
    	if (demoRingBuffer[0] == 'B'){
    		LPUART_WriteBlocking(MCXW_LPUART, HCI_Commands[1], HCI_CommandSizes[1]);

    		print_data = true;
    		expected_type = HCI_Command_Response;
    	}

    	vTaskDelay(20);

    	//    HCI_LE_SetEventMask,
    	demoRingBuffer[0] = 'C';
    	if (demoRingBuffer[0] == 'C'){
    		LPUART_WriteBlocking(MCXW_LPUART, HCI_Commands[2], HCI_CommandSizes[2]);

    		print_data = true;
    		expected_type = HCI_Command_Response;
    	}

    	vTaskDelay(20);

    	//    HCI_LE_SetScanParameters,
    	demoRingBuffer[0] = 'D';
    	if (demoRingBuffer[0] == 'D'){
    		LPUART_WriteBlocking(MCXW_LPUART, HCI_Commands[3], HCI_CommandSizes[3]);

    		print_data = true;
    		expected_type = HCI_Command_Response;
    	}

    	vTaskDelay(20);

    	//    HCI_LE_SetScanEnable,
    	demoRingBuffer[0] = 'E';
    	if (demoRingBuffer[0] == 'E'){
    		LPUART_WriteBlocking(MCXW_LPUART, HCI_Commands[4], HCI_CommandSizes[4]);

    		print_data = true;
    		expected_type = HCI_Advertising_Data;
    	}

    	vTaskDelay(20);

}


// ------------------------------------------------------------------------------------------

//capture and print if enabled.
/********************************************************************************************
	@brief : TODO: review Periodic function used for update all accelerometer values, for "other" task in main
	@return: None
*********************************************************************************************/
bool get_MCXW_Data(void)
{
	uint16_t i=0;
	bool update = false;
	uint8_t rem;

	switch (expected_type){
	case HCI_Command_Response:
		if (wrxIndex == 7) { //size of HCI Black Box command
			//full response received.
			activeBuffer[wrxIndex] = 0;

			if (print_data){
				print_data = false;

				PRINTF("Data received: ");
				uint8_t tempByte;
				for (i=0; i<wrxIndex; i++){
					tempByte = (uint8_t)activeBuffer[i];

					if (tempByte<=0xF)
						PRINTF("0x0%X ", tempByte);
					else if (tempByte>=0x10 && tempByte<=0xFF)
						PRINTF("0x%X ", tempByte);
					else {;}
				}
				PRINTF("\n\r");

				memset((void *)activeBuffer, '\0', sizeof(activeBuffer));
				wrxIndex=0;
			}
		}
		break;

	case HCI_Advertising_Data:
		if (bufferReady) {
			bufferReady = false;  // Clear flag
			buf_counter++;
			printOK = false;
		 //   HandleReceivedData(processingBuffer);  // Process full buffer

			switch (buf_seq){
			case first_mcxn_buffer:
				 memcpy((void*)collectorBuffer, (const void*)processingBuffer, MCXW_RING_BUFFER_SIZE);
				 buf_seq = append_new_data;
				break;
			case second_mcxn_buffer:
				; //not used case
				break;
			case append_new_data:

				if (!hci_event.append_bytes){
					memcpy((void*)(collectorBuffer), (const void*)processingBuffer, MCXW_RING_BUFFER_SIZE);
					rem = 0;
				}
				else
				{
					/* Bytes from previous package need to be appended. */
					last_event = hci_event.events;
					uint8_t last_ev_idx = hci_event.index[last_event];
					rem = hci_event.remaining_bytes;


					//NEED TO USE A TEMP BUFFER OR DO IT AT THE END.
					memcpy((void*)(mcxwTempBuf), (const void*)&collectorBuffer[last_ev_idx], rem);
					memset((void*)(collectorBuffer), 0, sizeof(collectorBuffer));

					//PRINTF("rem: %i", rem);

					memcpy((void*)(collectorBuffer), (const void*)&mcxwTempBuf[0], rem);


					if (rem + MCXW_RING_BUFFER_SIZE <= sizeof(collectorBuffer)) {
						memcpy((void*)(collectorBuffer), (const void*)processingBuffer, MCXW_RING_BUFFER_SIZE);
					}
					else {
						PRINTF("Error: rem");
					}

				}

				break;
			default:
				break;
			}


			//process HCI data in buffer streamed by MCXW236W
			//detect how many HCI LE events
			uint8_t idx=0;
			memset(&hci_event, 0, sizeof(hci_event));
			for (i=0; i< MCXW_RING_BUFFER_SIZE; i++)
			{
				if (collectorBuffer[i]==0x04 && collectorBuffer[i+1]==0x3E){
					hci_event.index[idx] = i;
					hci_event.size[idx] = collectorBuffer[i+2];

					//Number of events detected.
					idx++;
					hci_event.events = idx;
				}
			}

			/* Determine if the last hci frame is split or not
			   more likely the last event data will be split across
			   different packages. */
			last_event = hci_event.events - 1; //based 0 index
			hci_event.remaining_bytes = MCXW_RING_BUFFER_SIZE - hci_event.index[last_event];

			hci_event.append_bytes = true;
			hci_event.events--; //do not process the last event (as it is not whole)

			//bool process_last = true;
/*			if (hci_event.size[last_event] >= hci_event.remaining_bytes)
			{
				//last frame is split
				hci_event.append_bytes = true;
				hci_event.events--; //do not process the last event (as it is not whole)
			}
			else if (hci_event.size[last_event] == hci_event.remaining_bytes)
			{
				//last frame fits perfectly.
				hci_event.append_bytes = false;
			}
			else
			{
				//all other events but last
				hci_event.append_bytes = false;
			}
*/

			idx = 0;
			uint8_t total_events = hci_event.events;
			//split buffer data into hci le events
			while (total_events != 0)
			{
				//PRINTF("\r\n\r\nbuf: %i, index: %i--> ", buf_counter, hci_event.index[idx]);
				uint8_t start = hci_event.index[idx];
				//uint8_t end = start + hci_event.size[idx] + 2;
				uint8_t end = hci_event.index[idx+1];

				uint8_t pos = 0;
				for (i = start; i < end; i++)
				{
					hci_event.hci_frame[idx].hci_data[pos] = collectorBuffer[i];
					//PRINTF("%X ", hci_event.hci_frame[idx].hci_data[pos]);

					pos++;
				}

				total_events--;
				idx++;
			}

			/* copy the hci_event content into hci_processing for graphic functions */
			memcpy(&hci_processing, &hci_event, sizeof(hci_event_idx_t));
			idx = 0;

			//debugging uart hci issues
			counter++;
			if (counter == 20){
				counter = 0;
				LED_RED_ON();
				PRINTF("c %i \r\n", IRQ_counter100);
				last_time = lv_tick_get();
			}
			if (lv_tick_get() - last_time > 200)
				LED_RED_OFF();

			update = true; /* There is new HCI data */
			//reset to Zero indicates UART data is being receivd.
			debug_NO_UART_data = 0;

		}


		debug_NO_UART_data++;
		//runs every 5 ms
		if (debug_NO_UART_data >= 200 * 30){ //30 seconds
			//system crash, restart HCI block
			PRINTF("crash\r\n");
			HCI_Send_Commands();
		}

		break;
	default:
		break;
	}

	return update;

}

/********************************************************************************************
	@brief : Periodic function used for update all values, called for "other" task in main
	@return: None
*********************************************************************************************/
void update_values()
{
	bool updated = false;

	if (bufferReady == true)
	{
		//LED_RED_ON();
		updated = get_MCXW_Data();
		g_sensors_updated = updated;
		//LED_RED_OFF();  /* LED GPIO for time measuring */

	}

}
// ------------------------------------------------------------------------------------------



void initMCXW_UART(void)
{
	lpuart_config_t config;

	//Initializing serial port for MCXW236B
	/* attach FRO 12M to FLEXCOMM5 (debug console) */
	CLOCK_SetClkDiv(kCLOCK_DivFlexcom5Clk, 1u);
	CLOCK_AttachClk(MCXW_DEBUG_UART_CLK_ATTACH);
	RESET_ClearPeripheralReset(MCXW_DEBUG_UART_RST);
	//uint32_t uartClkSrcFreq = MCXW_DEBUG_UART_CLK_FREQ; //TODO: REview not needed.

	//MCXW236B serial init.
    /*
     * config.baudRate_Bps = 115200U;
     * config.parityMode = kLPUART_ParityDisabled;
     * config.stopBitCount = kLPUART_OneStopBit;
     * config.txFifoWatermark = 0;
     * config.rxFifoWatermark = 0;
     * config.enableTx = false;
     * config.enableRx = false;
     */
    LPUART_GetDefaultConfig(&config);
	config.baudRate_Bps = BOARD_MCXW_UART_BAUDRATE;
	config.enableTx     = true;
	config.enableRx     = true;

	LPUART_Init(MCXW_LPUART, &config, MCXW_LPUART_CLK_FREQ);

	/* Send g_tipString out. */
	LPUART_WriteBlocking(MCXW_LPUART, g_mcxwString, sizeof(g_mcxwString) / sizeof(g_mcxwString[0]));

	/* Enable RX interrupt. */
	LPUART_EnableInterrupts(MCXW_LPUART, kLPUART_RxDataRegFullInterruptEnable);
	EnableIRQ(MCXW_LPUART_IRQn);


}


