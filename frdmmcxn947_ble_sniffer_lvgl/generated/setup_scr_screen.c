/*
* Copyright 2025 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "fsl_debug_console.h"
#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"
#include "hci_uart.h"
#include "adv_app.h"
#include "board.h"


#define BUFFER_SIZE 120
#define BUFFER_SIZE1 20
#define RED_LED_ON_TIME 50

//Table drawing denitions
#define CELL_ROW0_COL0  0
#define CELL_ROW0_COL1  1
#define CELL_ROW0_COL2  2
#define CELL_ROW1_COL0  3
#define CELL_ROW1_COL1  4
#define CELL_ROW1_COL2  5
#define CELL_ROW2_COL0  6
#define CELL_ROW2_COL1  7
#define CELL_ROW2_COL2  8
#define CELL_ROW3_COL0  9
#define CELL_ROW3_COL1 10
#define CELL_ROW3_COL2 11

#define MAIN_TABLE1_UPD 1
#define MAIN_TABLE2_UPD 2

#define RAW_TABLE1_UPD 1
#define RAW_TABLE2_UPD 2
#define RAW_TABLE3_UPD 3
#define RAW_TABLE4_UPD 4

//Bar color definitions.
/*
#define GRAY_COLOR 0x525252
#define BROWN_COLOR 0x6c4f1c
#define RED_COLOR 0xce001f
#define ORANGE_COLOR 0xdf8300
#define YELLOW_COLOR 0x8f9225
#define GREEN_COLOR 0x3fa211
#define BLUE_COLOR 0x2092f1
#define PURPLE_COLOR 0x6900b9
#define PINK_COLOR 0xda05bc
#define OLIVE_COLOR 0x7a9842*/
// Colorblind-friendly and visually distinct bar color definitions
#define GRAY_COLOR   0x666666  // Slightly lighter for better contrast
#define BROWN_COLOR  0x8B5E3C  // Warmer and more distinguishable from gray
#define RED_COLOR    0xD73027  // More vivid and distinguishable from brown
#define ORANGE_COLOR 0xF46D43  // Softer orange with better contrast
#define YELLOW_COLOR 0xE6C229  // Brighter and more readable on light/dark backgrounds
#define GREEN_COLOR  0x1A9850  // More vibrant and colorblind-safe
#define BLUE_COLOR   0x4575B4  // Slightly deeper blue for better contrast
#define PURPLE_COLOR 0x7B3294  // More distinguishable from blue and pink
#define PINK_COLOR   0xE377C2  // Softer pink with better contrast
#define OLIVE_COLOR  0xA6BD4F  // Brighter and more distinct from green


typedef struct {
	uint32_t color_array[10];
	uint8_t index;
} bar_color_prop_t;

volatile static sensor_updates_t g_sensors_state       = {0};

const uint32_t bar_array[] = {GRAY_COLOR, BROWN_COLOR, RED_COLOR, ORANGE_COLOR,
		  YELLOW_COLOR, GREEN_COLOR, BLUE_COLOR, PURPLE_COLOR,
		  PINK_COLOR, OLIVE_COLOR};


typedef struct {
HCI_LE_Advertising_Report adv_report[LE_REPORT_NUMBER_MAX];
uint32_t ts_devUpdate[LE_REPORT_NUMBER_MAX]; //used for timestamp calc.
uint32_t ts_now[LE_REPORT_NUMBER_MAX];       //used for timeout calc. (30s after latest package)
uint8_t dev_count;
uint32_t bar_color[LE_REPORT_NUMBER_MAX];
uint8_t bar_index;
} ble_dev_report_collection_t;


typedef enum {
	sbdt_cat_none = 0,
	sbdt_cat_temp_degc = 4,
	sbdt_cat_voltage = 5,
	sbdt_cat_pressure = 6,
	sbdt_cat_accel_x = 7,
	sbdt_cat_accel_y = 8,
	sbdt_cat_accel_z = 9,
	sbdt_cat_ascii = 10,
	sbdt_cat_mag = 11,
	sbdt_cat_numeric = 12,
	sbdt_cat_other = 13,
	sbdt_cat_accel_xyz = 31 //requires further processing.
} sbdt_sensor_cat_t;

// Simulated RTC structure
typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
    uint16_t millis;  // 0–999
} rtc_time_t;

sbdt_sensor_cat_t check_sbdt(uint8_t sbdt_id);
void parse_accel_xyz(char *input, int16_t *gx, int16_t *gy, int16_t *gz);

//device functions
void insert_ble_device_at_start(const HCI_LE_Advertising_Report *new_report);
void insert_ble_device_at_end(const HCI_LE_Advertising_Report *new_report);
uint8_t get_ble_device_count(void);
void remove_ble_device(uint8_t index);
static uint8_t compare_bd_addr(const uint8_t *a, const uint8_t *b);
void remove_ble_device_by_address(const uint8_t *bd_addr);
void print_ble_devices(void);
void update_ble_device_by_index(uint8_t index, const HCI_LE_Advertising_Report *new_report);
uint8_t update_ble_device_by_address(const uint8_t *bd_addr, const HCI_LE_Advertising_Report *new_report);
uint8_t ble_device_exists(const uint8_t *bd_addr);
void update_all_ts_now(void);
uint8_t get_timeout_device_indexes(uint8_t timeout_indexes[]);
void clear_lvgl_table(lv_obj_t *table, uint16_t ctrl);
void Safely_Turn_RedLED(bool led_flag);
void DECODED_table_cell_update(lv_obj_t *table_ptr, uint8_t upd);
void RAW_table_cell_update(lv_obj_t *table_ptr, uint8_t upd);


char buffer[256];
uint8_t count1=0;
bool prt = false;


char strHCI[MCXW_STR_BUFFER_SIZE];
char strHCI_Expanded[MCXW_STR_BUFFER_SIZE*3];

uint8_t expansion = 0;
hci_event_idx_t hci_data;// = {.index = {0}, .header = {0}, .size = {0}};
HCI_LE_Frame_t hci_le_frame = { 0 };
ble_dev_report_collection_t bledev_list = {0};
HCI_LE_Advertising_Report dev = {0};

uint32_t start_ms = 0;
uint32_t now = 0;
uint32_t elapsed;
rtc_time_t rtc = {0};
char time_str[20];

bool dev1_update = false;
bool dev2_update = false;
bool raw3_update = false;
bool raw4_update = false;



// Update the RTC based on elapsed time in milliseconds
void update_rtc_time(rtc_time_t *rtc, uint32_t elapsed_ms) {
    // Convert current time to total milliseconds
    uint32_t total_ms = //rtc->hours * 3600000UL +
                        //rtc->minutes * 60000UL +
                        //rtc->seconds * 1000UL +
                        //rtc->millis +
                        elapsed_ms;

    // Break it back down into time fields
    rtc->hours   = (total_ms / 3600000UL) % 24;
    rtc->minutes = (total_ms / 60000UL) % 60;
    rtc->seconds = (total_ms / 1000UL) % 60;
    rtc->millis  = total_ms % 1000;

}

// Format RTC time into a string buffer
void format_rtc_time(const rtc_time_t *rtc, char *buffer, size_t size) {
    snprintf(buffer, size, "%02u:%02u:%02u.%03u",
             rtc->hours, rtc->minutes, rtc->seconds, rtc->millis);
}


void update_screen_values(lv_ui *ui)
{
	uint32_t led_blue_start_ms = 0;
	LED_GREEN_TOGGLE();

	if(true == sensor_updates_screen())
	{
		//g_sensors_state = get_values_state_screen();

		//check PCR register for Port0 for GPIO status.
		static uint32_t last_val = 0;
		uint32_t curr_val = *(volatile uint32_t *)0x40116080;
		if (curr_val != last_val) {
		    //printf("Register changed: 0x%08X → 0x%08X\n", last_val, curr_val);
		    last_val = curr_val;
		}

		//Turn Red LED when there is new packages for RED_LED_ON_TIME (ms)
		//Safely_Turn_RedLED(bool val);

		get_hci_data(&hci_data);

		//convert the HCI LE Event Data into hex string (raw)
		memset(strHCI, 0, sizeof(strHCI));
		process_hci_data(&hci_data, strHCI);
		memset(&hci_le_frame, 0, sizeof(hci_le_frame));

		//process all events
		uint8_t events= hci_data.events; /* decode the HCI LE Event Data */
		if (stop_func)
			events = 0; //prevents the app to continue to run.


		for (uint8_t i=0; i< events; i++){
			memset(&hci_le_frame, 0, sizeof(HCI_LE_Frame_t));
			parse_hci_advertising_report(hci_data.hci_frame[i].hci_data, hci_data.size[i], &hci_le_frame);

			//process all reports per received buffers
			uint8_t reports = hci_le_frame.num_reports;
			char *dev_name;
			for (uint8_t j=0; j< reports; j++)
			{
				dev_name = &hci_le_frame.adv_report[j].ADV_Data.beacon_name[0];
				if (hci_le_frame.adv_report[j].ADV_Data.NXP_SBDT_Sensor &&
						!strncmp(dev_name, "NXP", strlen("NXP")))
				{
					uint8_t* current_dev_addr;
					current_dev_addr = &hci_le_frame.adv_report[j].bd_addr[0]; //ble device address

					/* device already exists in the list. */
					if (ble_device_exists(current_dev_addr)) {

						//device must be updated.
						uint8_t index;
						index = update_ble_device_by_address(current_dev_addr,
								&hci_le_frame.adv_report[j]);

						bledev_list.ts_devUpdate[index] = lv_tick_get();

						if (index == 0)
							dev1_update = true;
						else if (index == 1)
							dev2_update = true;
						else if (index == 2)
							raw3_update = true;
						else if (index == 3)
							raw4_update = true;
						else {;}

						PRINTF("upd %i\n", bledev_list.dev_count);
					}
					/* device not found. */
					else
					{
						//Device must be inserted.
						insert_ble_device_at_start(&hci_le_frame.adv_report[j]);
						bledev_list.ts_devUpdate[0] = lv_tick_get();

						if (bledev_list.dev_count >= 1)
							dev1_update = true; //index0
						if (bledev_list.dev_count >= 2)
							dev2_update = true;
						if (bledev_list.dev_count >= 3)
							raw3_update = true;
						if (bledev_list.dev_count >= 4)
							raw4_update = true;


						uint8_t bar_index = bledev_list.bar_index % 10;
						bledev_list.bar_color[0] = bar_array[bar_index];
						bledev_list.bar_index = bar_index + 1; //update index

						PRINTF("add %i\n", bledev_list.dev_count);

					}


					//Blue LED blinks to indicate new NXP adv package received
					LED_BLUE_ON();
					led_blue_start_ms = lv_tick_get();

					//bledev_list.bar_color[bledev_list.dev_count] = bar_array[bledev_list.dev_count];
				}
			}
		} //end for events

		//power off BLue LED after 150ms
		if (lv_tick_get() - led_blue_start_ms > 200){
			LED_BLUE_OFF();
		}


		//update parameter ts_now on all the devices to calculate timeout
		update_all_ts_now();
		//PRINTF("chk %i\n", bledev_list.dev_count);

	    uint8_t timeout_index[LE_REPORT_NUMBER_MAX];
	    uint8_t timeout_count = get_timeout_device_indexes(timeout_index);

	    if (timeout_count > 0)
	    {
	    	PRINTF("to%i dc%i\n\r", timeout_count, bledev_list.dev_count);

			// Sort descending
			for (uint8_t i = 0; i < timeout_count - 1; i++) {
				for (uint8_t j = i + 1; j < timeout_count; j++) {
					if (timeout_index[i] < timeout_index[j]) {
						uint8_t tmp = timeout_index[i];
						timeout_index[i] = timeout_index[j];
						timeout_index[j] = tmp;
					}
				}
			}

			// Safely remove and check if table requires to be cleared.
			for (uint8_t i = 0; i < timeout_count; i++) {
				remove_ble_device(timeout_index[i]);
			}

			if (get_ble_device_count() == 0){

				clear_lvgl_table(ui->screen_table_1, 0);
				clear_lvgl_table(ui->screen_table_2, 0);
				clear_lvgl_table(ui->screen_table_raw_1, 0);
				clear_lvgl_table(ui->screen_table_raw_2, 0);
				clear_lvgl_table(ui->screen_table_raw_3, 0);
				clear_lvgl_table(ui->screen_table_raw_4, 0);
				dev1_update = false;
				dev2_update = false;
				raw3_update = false;
				raw4_update = false;
			}
			else if (get_ble_device_count() == 1){

				clear_lvgl_table(ui->screen_table_2, 0);
				clear_lvgl_table(ui->screen_table_raw_2, 0);
				clear_lvgl_table(ui->screen_table_raw_3, 0);
				clear_lvgl_table(ui->screen_table_raw_4, 0);
				dev2_update = false;
				raw3_update = false;
				raw4_update = false;

				DECODED_table_cell_update(ui->screen_table_1, MAIN_TABLE1_UPD);
				RAW_table_cell_update(ui->screen_table_raw_1, RAW_TABLE1_UPD);
			}
			else if (get_ble_device_count() == 2){

				clear_lvgl_table(ui->screen_table_raw_3, 0);
				clear_lvgl_table(ui->screen_table_raw_4, 0);
				raw3_update = false;
				raw4_update = false;

				DECODED_table_cell_update(ui->screen_table_1, MAIN_TABLE1_UPD);
				DECODED_table_cell_update(ui->screen_table_2, MAIN_TABLE2_UPD);
				RAW_table_cell_update(ui->screen_table_raw_1, RAW_TABLE1_UPD);
				RAW_table_cell_update(ui->screen_table_raw_2, RAW_TABLE2_UPD);
			}

			else if (get_ble_device_count() == 3){

				clear_lvgl_table(ui->screen_table_raw_4, 0);
				raw4_update = false;
				RAW_table_cell_update(ui->screen_table_raw_3, RAW_TABLE3_UPD);
			}

			else if (get_ble_device_count() == 4){
				RAW_table_cell_update(ui->screen_table_raw_4, RAW_TABLE4_UPD);
			}

			else {
				;
			}
	    }


		//Update tables in display first
		if (dev1_update){
			dev1_update = false;
			lv_obj_set_style_bg_color(ui->screen_lbl_back_1, lv_color_hex(bledev_list.bar_color[0]),
					                      LV_PART_MAIN|LV_STATE_DEFAULT);

			lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_1, lv_color_hex(bledev_list.bar_color[0]),
								                      LV_PART_MAIN|LV_STATE_DEFAULT);

			DECODED_table_cell_update(ui->screen_table_1, MAIN_TABLE1_UPD);
			RAW_table_cell_update(ui->screen_table_raw_1, RAW_TABLE1_UPD);
		}
		if (dev2_update){
			dev2_update = false;
			lv_obj_set_style_bg_color(ui->screen_lbl_back_2, lv_color_hex(bledev_list.bar_color[1]),
					                      LV_PART_MAIN|LV_STATE_DEFAULT);

			lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_2, lv_color_hex(bledev_list.bar_color[1]),
											                      LV_PART_MAIN|LV_STATE_DEFAULT);

			DECODED_table_cell_update(ui->screen_table_2, MAIN_TABLE2_UPD);
			RAW_table_cell_update(ui->screen_table_raw_2, RAW_TABLE2_UPD);
		}

		if (raw3_update){
			raw3_update = false;
			RAW_table_cell_update(ui->screen_table_raw_3, RAW_TABLE3_UPD);

			lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_3, lv_color_hex(bledev_list.bar_color[2]),
																  LV_PART_MAIN|LV_STATE_DEFAULT);
		}

		if (raw4_update){
			raw4_update = false;
			RAW_table_cell_update(ui->screen_table_raw_4, RAW_TABLE4_UPD);

			lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_4, lv_color_hex(bledev_list.bar_color[3]),
																  LV_PART_MAIN|LV_STATE_DEFAULT);
		}


		// ------------------------------------------
	}
}

void setup_scr_screen(lv_ui *ui)
{
    //Write codes screen
    ui->screen = lv_obj_create(NULL);
    lv_obj_set_size(ui->screen, 480, 320);
    lv_obj_set_scrollbar_mode(ui->screen, LV_SCROLLBAR_MODE_OFF);

    start_ms = lv_tick_get(); /* TimeStamp base*/

    //Write style for screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen, lv_color_hex(0x121414), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_btn_1
    ui->screen_btn_1 = lv_btn_create(ui->screen);
    ui->screen_btn_1_label = lv_label_create(ui->screen_btn_1);
    lv_label_set_text(ui->screen_btn_1_label, "Filter");
    lv_label_set_long_mode(ui->screen_btn_1_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_btn_1_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_btn_1, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_btn_1_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_btn_1, 215, 278);
    lv_obj_set_size(ui->screen_btn_1, 80, 30);

    //Write style for screen_btn_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_btn_1, lv_color_hex(0xdf8300), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_btn_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_btn_1, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_btn_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_btn_1, lv_color_hex(0x2e0000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_btn_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_btn_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_btn_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_add_flag(ui->screen_btn_1, LV_OBJ_FLAG_HIDDEN);  // Hide the button


    //Write codes screen_btn_decode
    ui->screen_btn_decode = lv_btn_create(ui->screen);
    ui->screen_btn_decode_label = lv_label_create(ui->screen_btn_decode);
    lv_label_set_text(ui->screen_btn_decode_label, "Raw");
    lv_label_set_long_mode(ui->screen_btn_decode_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_btn_decode_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_btn_decode, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_btn_decode_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_btn_decode, 302, 274);
    lv_obj_set_size(ui->screen_btn_decode, 80, 30);

    //Write style for screen_btn_decode, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_btn_decode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_btn_decode, lv_color_hex(0xdf8300), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_btn_decode, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_btn_decode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_btn_decode, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_btn_decode, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_btn_decode, lv_color_hex(0x2e0000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_btn_decode, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_btn_decode, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_btn_decode, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_btn_stop
    ui->screen_btn_stop = lv_btn_create(ui->screen);
    ui->screen_btn_stop_label = lv_label_create(ui->screen_btn_stop);
    lv_label_set_text(ui->screen_btn_stop_label, "Stop");
    lv_label_set_long_mode(ui->screen_btn_stop_label, LV_LABEL_LONG_WRAP);
    lv_obj_align(ui->screen_btn_stop_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_pad_all(ui->screen_btn_stop, 0, LV_STATE_DEFAULT);
    lv_obj_set_width(ui->screen_btn_stop_label, LV_PCT(100));
    lv_obj_set_pos(ui->screen_btn_stop, 398, 274);
    lv_obj_set_size(ui->screen_btn_stop, 60, 30);

    //Write style for screen_btn_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_btn_stop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_btn_stop, 3, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_btn_stop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_btn_stop, lv_color_hex(0xdf8300), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_btn_stop, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_btn_stop, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_btn_stop, lv_color_hex(0x2e0000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_btn_stop, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_btn_stop, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_btn_stop, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_cont_decoded
    ui->screen_cont_decoded = lv_obj_create(ui->screen);
    lv_obj_set_pos(ui->screen_cont_decoded, 9, 14);
    lv_obj_set_size(ui->screen_cont_decoded, 463, 250);
    lv_obj_set_scrollbar_mode(ui->screen_cont_decoded, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_cont_decoded, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_cont_decoded, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_cont_decoded, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_cont_decoded, lv_color_hex(0x7f5c1d), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_cont_decoded, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_cont_decoded, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_cont_decoded, lv_color_hex(0x121414), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_cont_decoded, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_cont_decoded, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_2
    ui->screen_lbl_back_2 = lv_label_create(ui->screen_cont_decoded);
    lv_label_set_text(ui->screen_lbl_back_2, "");
    lv_label_set_long_mode(ui->screen_lbl_back_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_2, 8, 134);
    lv_obj_set_size(ui->screen_lbl_back_2, 442, 26);

    //Write style for screen_lbl_back_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_2, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_1
    ui->screen_lbl_back_1 = lv_label_create(ui->screen_cont_decoded);
    lv_label_set_text(ui->screen_lbl_back_1, "");
    lv_label_set_long_mode(ui->screen_lbl_back_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_1, 8, 15);
    lv_obj_set_size(ui->screen_lbl_back_1, 442, 26);

    //Write style for screen_lbl_back_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_1, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_table_2
    ui->screen_table_2 = lv_table_create(ui->screen_cont_decoded);
    lv_table_set_col_cnt(ui->screen_table_2,3);
    lv_table_set_row_cnt(ui->screen_table_2,4);
    //lv_obj_set_size(ui->screen_table_2, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_2, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_2, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_2, 2, 134); // Set width for column 2
    lv_table_set_cell_value(ui->screen_table_2,0,0,"");
    lv_table_set_cell_value(ui->screen_table_2,1,0,"");
    lv_table_set_cell_value(ui->screen_table_2,2,0,"");
    lv_table_set_cell_value(ui->screen_table_2,3,0,"");
    lv_table_set_cell_value(ui->screen_table_2,0,1,"");
    lv_table_set_cell_value(ui->screen_table_2,1,1,"");
    lv_table_set_cell_value(ui->screen_table_2,2,1,"");
    lv_table_set_cell_value(ui->screen_table_2,3,1,"");
    lv_table_set_cell_value(ui->screen_table_2,0,2,"");
    lv_table_set_cell_value(ui->screen_table_2,1,2,"");
    lv_table_set_cell_value(ui->screen_table_2,2,2,"");
    lv_table_set_cell_value(ui->screen_table_2,3,2,"");
    lv_obj_set_pos(ui->screen_table_2, 6, 134);

    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_2, 3, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
    //lv_table_set_cell_value(ui->screen_table_2, 3, 1, "");
    lv_obj_set_scrollbar_mode(ui->screen_table_2, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_table_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_2, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_2, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_2, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_2, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_2, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_2, LV_TEXT_ALIGN_CENTER, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_2, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_2, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_2, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_2, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_2, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_2, 6, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_2, 4, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_2, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_2, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes screen_table_1
    ui->screen_table_1 = lv_table_create(ui->screen_cont_decoded);
    lv_table_set_col_cnt(ui->screen_table_1,3);
    lv_table_set_row_cnt(ui->screen_table_1,4);
    //lv_obj_set_size(ui->screen_table_1, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_1, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_1, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_1, 2, 134); // Set width for column 2
    
    lv_table_set_cell_value(ui->screen_table_1,0,0,"");
    lv_table_set_cell_value(ui->screen_table_1,1,0,"");
    lv_table_set_cell_value(ui->screen_table_1,2,0,"");
    lv_table_set_cell_value(ui->screen_table_1,3,0,"");
    lv_table_set_cell_value(ui->screen_table_1,0,1,"");
    lv_table_set_cell_value(ui->screen_table_1,1,1,"");
    lv_table_set_cell_value(ui->screen_table_1,2,1,"");
    lv_table_set_cell_value(ui->screen_table_1,3,1,"");
    lv_table_set_cell_value(ui->screen_table_1,0,2,"");
    lv_table_set_cell_value(ui->screen_table_1,1,2,"");
    lv_table_set_cell_value(ui->screen_table_1,2,2,"");
    lv_table_set_cell_value(ui->screen_table_1,3,2,"");
    lv_obj_set_pos(ui->screen_table_1, 6, 14);

    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_1, 3, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
    //lv_table_set_cell_value(ui->screen_table_1, 3, 1, "");
    lv_obj_set_scrollbar_mode(ui->screen_table_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_table_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_1, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_1, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_1, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_1, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_1, LV_TEXT_ALIGN_CENTER, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_1, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_1, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_1, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_1, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_1, 6, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_1, 4, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_1, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_1, 2, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Sometimes the merged cell doesn't redraw properly unless you force it:
    lv_obj_invalidate(ui->screen_table_1);
    //Sometimes the merged cell doesn't redraw properly unless you force it:
    lv_obj_invalidate(ui->screen_table_2);

    //Write codes screen_cont_raw
    ui->screen_cont_raw = lv_obj_create(ui->screen);
    lv_obj_set_pos(ui->screen_cont_raw, 9, 14);
    lv_obj_set_size(ui->screen_cont_raw, 463, 250);
    lv_obj_set_scrollbar_mode(ui->screen_cont_raw, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_flag(ui->screen_cont_raw, LV_OBJ_FLAG_HIDDEN);

    //Write style for screen_cont_raw, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_border_width(ui->screen_cont_raw, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_cont_raw, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_cont_raw, lv_color_hex(0x7f5c1d), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_cont_raw, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_cont_raw, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_cont_raw, lv_color_hex(0x121414), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_cont_raw, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_cont_raw, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_raw_1
    ui->screen_lbl_back_raw_1 = lv_label_create(ui->screen_cont_raw);
    lv_label_set_text(ui->screen_lbl_back_raw_1, "");
    lv_label_set_long_mode(ui->screen_lbl_back_raw_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_raw_1, 8, 15);
    lv_obj_set_size(ui->screen_lbl_back_raw_1, 442, 20);

    //Write style for screen_lbl_back_raw_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_raw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_1, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_raw_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_raw_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_raw_1, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_raw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_raw_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_raw_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_table_raw_1
    ui->screen_table_raw_1 = lv_table_create(ui->screen_cont_raw);
    lv_table_set_col_cnt(ui->screen_table_raw_1,3);
    lv_table_set_row_cnt(ui->screen_table_raw_1,2);
	//lv_obj_set_size(ui->screen_table_1, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_raw_1, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_raw_1, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_raw_1, 2, 134); // Set width for column 2
    lv_table_set_cell_value(ui->screen_table_raw_1,0,0,"");
    lv_table_set_cell_value(ui->screen_table_raw_1,1,0,"");
    lv_table_set_cell_value(ui->screen_table_raw_1,0,1,"");
    lv_table_set_cell_value(ui->screen_table_raw_1,1,1,"");
    lv_table_set_cell_value(ui->screen_table_raw_1,0,2,"");
    lv_table_set_cell_value(ui->screen_table_raw_1,1,2,"");
    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_raw_1, 1, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
	lv_table_add_cell_ctrl(ui->screen_table_raw_1, 1, 1, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
    lv_obj_invalidate(ui->screen_table_raw_1);
	
    lv_obj_set_pos(ui->screen_table_raw_1, 6, 14);
    lv_obj_set_scrollbar_mode(ui->screen_table_raw_1, LV_SCROLLBAR_MODE_OFF);

    //Write style for screen_table_raw_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_1, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_1, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_raw_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_raw_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_raw_1, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_raw_1, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_raw_1, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_raw_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_raw_1, LV_TEXT_ALIGN_LEFT, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_1, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_1, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_1, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_1, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_1, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_raw_1, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_1, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_1, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_1, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_raw_2
    ui->screen_lbl_back_raw_2 = lv_label_create(ui->screen_cont_raw);
    lv_label_set_text(ui->screen_lbl_back_raw_2, "");
    lv_label_set_long_mode(ui->screen_lbl_back_raw_2, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_raw_2, 8, 73);
    lv_obj_set_size(ui->screen_lbl_back_raw_2, 442, 20);

    //Write style for screen_lbl_back_raw_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_raw_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_2, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_raw_2, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_raw_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_raw_2, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_raw_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_raw_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_raw_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_table_raw_2
    ui->screen_table_raw_2 = lv_table_create(ui->screen_cont_raw);
    lv_table_set_col_cnt(ui->screen_table_raw_2,3);
    lv_table_set_row_cnt(ui->screen_table_raw_2,2);
	//lv_obj_set_size(ui->screen_table_1, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_raw_2, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_raw_2, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_raw_2, 2, 134); // Set width for column 2
    lv_table_set_cell_value(ui->screen_table_raw_2,0,0,"Beacon Name");
    lv_table_set_cell_value(ui->screen_table_raw_2,1,0,"");
    lv_table_set_cell_value(ui->screen_table_raw_2,0,1,"RSSI [dBm]");
    lv_table_set_cell_value(ui->screen_table_raw_2,1,1,"");
    lv_table_set_cell_value(ui->screen_table_raw_2,0,2,"TimeStamp");
    lv_table_set_cell_value(ui->screen_table_raw_2,1,2,"--");
    lv_obj_set_pos(ui->screen_table_raw_2, 6, 72);
    lv_obj_set_scrollbar_mode(ui->screen_table_raw_2, LV_SCROLLBAR_MODE_OFF);
    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_raw_2, 1, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
	lv_table_add_cell_ctrl(ui->screen_table_raw_2, 1, 1, LV_TABLE_CELL_CTRL_MERGE_RIGHT);

    //Write style for screen_table_raw_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_2, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_2, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_2, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_raw_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_raw_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_raw_2, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_raw_2, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_raw_2, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_raw_2, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_raw_2, LV_TEXT_ALIGN_LEFT, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_2, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_2, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_2, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_2, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_2, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_raw_2, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_2, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_2, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_2, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_raw_3
    ui->screen_lbl_back_raw_3 = lv_label_create(ui->screen_cont_raw);
    lv_label_set_text(ui->screen_lbl_back_raw_3, "");
    lv_label_set_long_mode(ui->screen_lbl_back_raw_3, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_raw_3, 8, 131);
    lv_obj_set_size(ui->screen_lbl_back_raw_3, 442, 20);

    //Write style for screen_lbl_back_raw_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_raw_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_3, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_raw_3, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_raw_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_raw_3, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_raw_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_raw_3, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_raw_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_table_raw_3
    ui->screen_table_raw_3 = lv_table_create(ui->screen_cont_raw);
    lv_table_set_col_cnt(ui->screen_table_raw_3,3);
    lv_table_set_row_cnt(ui->screen_table_raw_3,2);
	//lv_obj_set_size(ui->screen_table_1, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_raw_3, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_raw_3, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_raw_3, 2, 134); // Set width for column 2
    lv_table_set_cell_value(ui->screen_table_raw_3,0,0,"Beacon Name");
    lv_table_set_cell_value(ui->screen_table_raw_3,1,0,"");
    lv_table_set_cell_value(ui->screen_table_raw_3,0,1,"RSSI [dBm]");
    lv_table_set_cell_value(ui->screen_table_raw_3,1,1,"");
    lv_table_set_cell_value(ui->screen_table_raw_3,0,2,"TimeStamp");
    lv_table_set_cell_value(ui->screen_table_raw_3,1,2,"--");
    lv_obj_set_pos(ui->screen_table_raw_3, 6, 130);
    lv_obj_set_scrollbar_mode(ui->screen_table_raw_3, LV_SCROLLBAR_MODE_OFF);
    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_raw_3, 1, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
	lv_table_add_cell_ctrl(ui->screen_table_raw_3, 1, 1, LV_TABLE_CELL_CTRL_MERGE_RIGHT);

    //Write style for screen_table_raw_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_3, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_3, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_3, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_raw_3, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_raw_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_raw_3, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_raw_3, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_raw_3, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_raw_3, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_raw_3, LV_TEXT_ALIGN_LEFT, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_3, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_3, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_3, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_3, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_3, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_raw_3, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_3, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_3, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_3, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes screen_lbl_back_raw_4
    ui->screen_lbl_back_raw_4 = lv_label_create(ui->screen_cont_raw);
    lv_label_set_text(ui->screen_lbl_back_raw_4, "");
    lv_label_set_long_mode(ui->screen_lbl_back_raw_4, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_lbl_back_raw_4, 8, 189);
    lv_obj_set_size(ui->screen_lbl_back_raw_4, 442, 20);

    //Write style for screen_lbl_back_raw_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_bg_opa(ui->screen_lbl_back_raw_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_lbl_back_raw_4, lv_color_hex(0x2092f1), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_lbl_back_raw_4, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_lbl_back_raw_4, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_lbl_back_raw_4, &lv_font_montserratMedium_16, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_lbl_back_raw_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_lbl_back_raw_4, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_lbl_back_raw_4, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_lbl_back_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write codes screen_table_raw_4
    ui->screen_table_raw_4 = lv_table_create(ui->screen_cont_raw);
    lv_table_set_col_cnt(ui->screen_table_raw_4,3);
    lv_table_set_row_cnt(ui->screen_table_raw_4,2);
	//lv_obj_set_size(ui->screen_table_1, 450, 120); //table size
    lv_table_set_col_width(ui->screen_table_raw_4, 0, 155); // Set width for column 0
    lv_table_set_col_width(ui->screen_table_raw_4, 1, 155); // Set width for column 1
    lv_table_set_col_width(ui->screen_table_raw_4, 2, 134); // Set width for column 2
    lv_table_set_cell_value(ui->screen_table_raw_4,0,0,"Beacon Name");
    lv_table_set_cell_value(ui->screen_table_raw_4,1,0,"");
    lv_table_set_cell_value(ui->screen_table_raw_4,0,1,"RSSI [dBm]");
    lv_table_set_cell_value(ui->screen_table_raw_4,1,1,"");
    lv_table_set_cell_value(ui->screen_table_raw_4,0,2,"TimeStamp");
    lv_table_set_cell_value(ui->screen_table_raw_4,1,2,"--");
    lv_obj_set_pos(ui->screen_table_raw_4, 6, 188);
    lv_obj_set_scrollbar_mode(ui->screen_table_raw_4, LV_SCROLLBAR_MODE_OFF);
    //merge cells
    lv_table_add_cell_ctrl(ui->screen_table_raw_4, 1, 0, LV_TABLE_CELL_CTRL_MERGE_RIGHT);
	lv_table_add_cell_ctrl(ui->screen_table_raw_4, 1, 1, LV_TABLE_CELL_CTRL_MERGE_RIGHT);

    //Write style for screen_table_raw_4, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_4, 1, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_4, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_4, lv_color_hex(0xd5dee6), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_4, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_table_raw_4, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_table_raw_4, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //Write style for screen_table_raw_4, Part: LV_PART_ITEMS, State: LV_STATE_DEFAULT.
    lv_obj_set_style_text_color(ui->screen_table_raw_4, lv_color_hex(0xffffff), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_table_raw_4, &lv_font_montserratMedium_14, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_table_raw_4, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_table_raw_4, LV_TEXT_ALIGN_LEFT, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_table_raw_4, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_table_raw_4, 1, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_opa(ui->screen_table_raw_4, 255, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(ui->screen_table_raw_4, lv_color_hex(0xd5dee6), LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(ui->screen_table_raw_4, LV_BORDER_SIDE_FULL, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(ui->screen_table_raw_4, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_table_raw_4, 3, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_table_raw_4, 5, LV_PART_ITEMS|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_table_raw_4, 0, LV_PART_ITEMS|LV_STATE_DEFAULT);

    //Write codes screen_label_1
    ui->screen_label_1 = lv_label_create(ui->screen);
    lv_label_set_text(ui->screen_label_1, "BLE Sniffer - Sensors v1.0");
    lv_label_set_long_mode(ui->screen_label_1, LV_LABEL_LONG_WRAP);
    lv_obj_set_pos(ui->screen_label_1, 40, 8);
    lv_obj_set_size(ui->screen_label_1, 190, 15);

    //Write style for screen_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
    lv_obj_set_style_pad_top(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_bottom(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_left(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_pad_right(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui->screen_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui->screen_label_1, lv_color_hex(0x121414), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_bg_grad_dir(ui->screen_label_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_radius(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(ui->screen_label_1, lv_color_hex(0xd6d5d5), LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui->screen_label_1, &lv_font_montserratMedium_14, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ui->screen_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_line_space(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui->screen_label_1, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);


    //Write codes screen_label_1
	ui->screen_label_1 = lv_label_create(ui->screen);
	lv_label_set_text(ui->screen_label_1, "");
	lv_label_set_long_mode(ui->screen_label_1, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->screen_label_1, 12, 57);
	lv_obj_set_size(ui->screen_label_1, 459, 252);

	//Write style for screen_label_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->screen_label_1, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->screen_label_1, &lv_font_montserratMedium_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->screen_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->screen_label_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->screen_label_1, LV_TEXT_ALIGN_LEFT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->screen_label_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->screen_label_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->screen_label_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->screen_label_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_flag(ui->screen_label_1, LV_OBJ_FLAG_HIDDEN); /*hidden for now*/

    //The custom code of screen.


    //Update current screen layout.
    lv_obj_update_layout(ui->screen);

    //Init events for screen.
    events_init_screen(ui);
}

sbdt_sensor_cat_t check_sbdt(uint8_t sbdt_id)
{
	sbdt_sensor_cat_t sbdt_cat = sbdt_cat_none;

	if (sbdt_id >= 0x01 && sbdt_id <= 0x2C){
		sbdt_cat = sbdt_cat_ascii;
	}
	else if (sbdt_id >= 0x35 && sbdt_id <= 0x38){
		sbdt_cat = sbdt_cat_numeric;
	}
	//temperature sbdt types
	//lowg, 4dof, 6dof, MPL3115, IN100, NTM, NBP
	else if ((sbdt_id == 0x3E) || (sbdt_id == 0x5F) || (sbdt_id == 0x76) ||
			 (sbdt_id == 0x92) || (sbdt_id == 0x9B) || (sbdt_id == 0xB7) ||
			 (sbdt_id == 0xE8)){
		sbdt_cat = sbdt_cat_temp_degc;
	}
	//voltage sbdt types
	//IN100, NTM, NBP
	else if ((sbdt_id == 0x9A) || (sbdt_id == 0xB6 ) || (sbdt_id == 0xE6)){
		sbdt_cat = sbdt_cat_voltage;
	}
	//pressure sbdt types
	//MPL3115, IN100, NTM, NBP
	else if ((sbdt_id == 0x8E) || (sbdt_id == 0xB1) || (sbdt_id == 0xB2) ||
			 (sbdt_id == 0xE7) || (sbdt_id == 0xE8)){
		sbdt_cat = sbdt_cat_pressure;
	}
	//accelerometer - all axis sbdt types
	//lowg
	else if ((sbdt_id == 0x40) || (sbdt_id == 0x45) || (sbdt_id == 0x4A) ||
			 (sbdt_id == 0x4F)){
		sbdt_cat = sbdt_cat_accel_xyz;
	}
	//accelerometer - x-axis sbdt types
	//lowg, 4dof, 6dof, ntm, nbp
	else if ((sbdt_id == 0x41) || (sbdt_id == 0x46) || (sbdt_id == 0x4B) ||
			 (sbdt_id == 0x50) || (sbdt_id == 0x66) || (sbdt_id == 0x69) ||
			 (sbdt_id == 0x7D) || (sbdt_id == 0x80) ||
			 ((sbdt_id >= 0xB8) && (sbdt_id <= 0xBC)) || //ntm
			 (sbdt_id == 0xED)){ //nbp
		sbdt_cat = sbdt_cat_accel_x;
	}
	//accelerometer - y-axis sbdt types
	//lowg, 4dof, 6dof,
	else if ((sbdt_id == 0x42) || (sbdt_id == 0x47) || (sbdt_id == 0x4C) ||
			 (sbdt_id == 0x51) || (sbdt_id == 0x67) || (sbdt_id == 0x6A) ||
			 (sbdt_id == 0x7E) || (sbdt_id == 0x81)) {
		sbdt_cat = sbdt_cat_accel_y;
	}
	//accelerometer - z-axis sbdt types
	//lowg, 4dof, 6dof,
	else if ((sbdt_id == 0x43) || (sbdt_id == 0x48) || (sbdt_id == 0x4D) ||
			 (sbdt_id == 0x52) || (sbdt_id == 0x68) || (sbdt_id == 0x6B) ||
			 (sbdt_id == 0x7F) || (sbdt_id == 0x82) ||
			 ((sbdt_id >= 0xBD) && (sbdt_id <= 0xC0)) || //ntm
			 (sbdt_id == 0xEE)){ //nbp
		sbdt_cat = sbdt_cat_accel_z;
	}
	//magnetometer sbdt types, nmh1000
	else if (sbdt_id == 0x87){
		sbdt_cat = sbdt_cat_mag;
	}

	return sbdt_cat;

}

void parse_accel_xyz(char *input, int16_t *gx, int16_t *gy, int16_t *gz) {
    char buffer[64];
    strncpy(buffer, input, sizeof(buffer));
    buffer[sizeof(buffer) - 1] = '\0';  // Ensure null-termination

    char *token = strtok(buffer, " ");
	char *prev = NULL;

	while (token != NULL) {
		if (strcmp(token, "mGX") == 0 && prev) *gx = atoi(prev);
		else if (strcmp(token, "mGY") == 0 && prev) *gy = atoi(prev);
		else if (strcmp(token, "mGZ") == 0 && prev) *gz = atoi(prev);

		prev = token;
		token = strtok(NULL, " ");
	}

}

void insert_ble_device_at_start(const HCI_LE_Advertising_Report *new_report)
{
    if (bledev_list.dev_count >= LE_REPORT_NUMBER_MAX) {
        printf("Device list is full.\n");
        return;
    }
    for (uint8_t i = bledev_list.dev_count; i > 0; i--) {
        memcpy(&bledev_list.adv_report[i], &bledev_list.adv_report[i - 1], sizeof(HCI_LE_Advertising_Report));
        bledev_list.ts_devUpdate[i] = bledev_list.ts_devUpdate[i - 1];
		bledev_list.ts_now[i] = bledev_list.ts_now[i - 1];
		//test bar colors
		bledev_list.bar_color[i] = bledev_list.bar_color[i - 1];

    }
    memcpy(&bledev_list.adv_report[0], new_report, sizeof(HCI_LE_Advertising_Report));
    //bledev_list.ts_devUpdate[0] = tick; //updated when report is inserted.
    //bledev_list.ts_now[0] = tick;

    bledev_list.dev_count++;
}

void insert_ble_device_at_end(const HCI_LE_Advertising_Report *new_report) {
    if (bledev_list.dev_count >= LE_REPORT_NUMBER_MAX) {
        printf("Device list is full.\n");
        return;
    }
    memcpy(&bledev_list.adv_report[bledev_list.dev_count], new_report, sizeof(HCI_LE_Advertising_Report));
    bledev_list.dev_count++;
}

uint8_t get_ble_device_count(void) {
    return bledev_list.dev_count;
}

void remove_ble_device(uint8_t index) {
    if (index < 0 || index >= bledev_list.dev_count) {
        //PRINTF("Invalid index.\n");
        return;
    }
    for (uint8_t i = index; i < bledev_list.dev_count - 1; i++) {
        memcpy(&bledev_list.adv_report[i], &bledev_list.adv_report[i + 1], sizeof(HCI_LE_Advertising_Report));
        bledev_list.ts_devUpdate[i] = bledev_list.ts_devUpdate[i + 1];
        bledev_list.ts_now[i] = bledev_list.ts_now[i + 1];
        bledev_list.bar_color[i] = bledev_list.bar_color[i + 1];
    }

    bledev_list.dev_count--;
    PRINTF("rem %i ", bledev_list.dev_count);

    // Clear the unused last slot
	memset(&bledev_list.adv_report[bledev_list.dev_count], 0, sizeof(HCI_LE_Advertising_Report));
	bledev_list.ts_devUpdate[bledev_list.dev_count] = 0;
	bledev_list.ts_now[bledev_list.dev_count] = 0;
	bledev_list.bar_color[bledev_list.dev_count] = 0;

}

static uint8_t compare_bd_addr(const uint8_t *a, const uint8_t *b) {
    return memcmp(a, b, 6) == 0;
}

void remove_ble_device_by_address(const uint8_t *bd_addr) {
    for (uint8_t i = 0; i < bledev_list.dev_count; i++) {
        if (compare_bd_addr(bledev_list.adv_report[i].bd_addr, bd_addr)) {
            remove_ble_device(i);
         //   printf("Device at index %d removed by address.\n", i);
            return;
        }
    }
  //  printf("Device with given address not found.\n");
}

void update_ble_device_by_index(uint8_t index, const HCI_LE_Advertising_Report *new_report) {
    if (index < 0 || index >= bledev_list.dev_count) {
        printf("Invalid index for update.\n");
        return;
    }
    memcpy(&bledev_list.adv_report[index], new_report, sizeof(HCI_LE_Advertising_Report));
 //   printf("Device at index %d updated.\n", index);
}

uint8_t update_ble_device_by_address(const uint8_t *bd_addr, const HCI_LE_Advertising_Report *new_report) {
    for (uint8_t i = 0; i < bledev_list.dev_count; i++) {
        if (compare_bd_addr(bledev_list.adv_report[i].bd_addr, bd_addr)) {
            memcpy(&bledev_list.adv_report[i], new_report, sizeof(HCI_LE_Advertising_Report));
            //printf("Device at index %d updated by address.\n", i);
            return i; //return index
        }
    }

    //printf("Device with given address not found.\n");
    return 0xFF; //device not found
}

void print_ble_devices(void) {
    PRINTF("\nBLE Device List (%u devices):\n", bledev_list.dev_count);
    for (int i = 0; i < bledev_list.dev_count; i++) {
        PRINTF("[%d] RSSI: %d dBm | Addr: %02X:%02X:%02X:%02X:%02X:%02X\n",
               i,
               bledev_list.adv_report[i].rssi,
               bledev_list.adv_report[i].bd_addr[5],
               bledev_list.adv_report[i].bd_addr[4],
               bledev_list.adv_report[i].bd_addr[3],
               bledev_list.adv_report[i].bd_addr[2],
               bledev_list.adv_report[i].bd_addr[1],
               bledev_list.adv_report[i].bd_addr[0]);
    }
}

// Returns 1 if the device exists, 0 otherwise
uint8_t ble_device_exists(const uint8_t *bd_addr) {
    for (uint8_t i = 0; i < bledev_list.dev_count; i++) {
        if (compare_bd_addr(bledev_list.adv_report[i].bd_addr, bd_addr)) {
            return 1;
        }
    }
    return 0;
}

void update_all_ts_now(void)
{
    for (uint8_t i = 0; i < bledev_list.dev_count; i++) {
        bledev_list.ts_now[i] = lv_tick_get(); // snapshot of current time
    }
}


// Find all devices that have timed out (return count and fill array of indexes)
uint8_t get_timeout_device_indexes(uint8_t timeout_indexes[]) {
    uint8_t count = 0;

    for (uint8_t i = 0; i < bledev_list.dev_count; i++) {
        if ((bledev_list.ts_now[i] - bledev_list.ts_devUpdate[i]) > TIMEOUT_THRESHOLD_MS) {
            timeout_indexes[count++] = i;
        }
    }

    return count;
}

//if ctrl = 0, all the cells will be cleared.
void clear_lvgl_table(lv_obj_t *table, uint16_t ctrl) {
    uint16_t row_cnt = lv_table_get_row_cnt(table);
    uint16_t col_cnt = lv_table_get_col_cnt(table);

    /*LVGL 9*/
   /* lv_obj_invalidate(table); // optional: avoid per-cell redraws
    lv_obj_clear_flag(table, LV_OBJ_FLAG_SCROLLABLE); // optional visual tweak

    lv_disp_t *disp = lv_obj_get_disp(table);
    lv_disp_suspend(disp); // temporarily suspend drawing*/

    for (uint16_t r = 0; r < row_cnt; r++) {
		for (uint16_t c = 0; c < col_cnt; c++) {
			uint16_t bit_index = r * col_cnt + c;

			// If the corresponding bit is 0, this cell wasn't updated → clear it
			if (((ctrl >> bit_index) & 0x1) == 0) {
				const char *val = lv_table_get_cell_value(table, r, c);
				if (val && val[0] != '\0') {
					lv_table_set_cell_value(table, r, c, "");
				}
			}
		}
	}

	lv_obj_invalidate(table);
    //lv_disp_resume(disp); // resume drawing

}

void Safely_Turn_RedLED(bool led_flag)
{
	uint32_t led_red_start_ms = 0;

	if (!led_flag){
		LED_RED_ON();
		led_red_start_ms = lv_tick_get();
	}

	//power off BLue LED after 150ms
	if (lv_tick_get() - led_red_start_ms > RED_LED_ON_TIME){
		LED_RED_OFF();
	}
}

void DECODED_table_cell_update(lv_obj_t *table_ptr, uint8_t upd){

	uint16_t table_ctrl = 0;
	bool ascii_flag = false; /* check if ascii sbdt is detected */
	char ascii_str[50] = {'\0'};
	char *ptemp;
	uint8_t dev_index;

	//update main table index
	dev_index = (uint8_t)(upd - 1);

	lv_table_set_cell_value(table_ptr, 0, 0,
			bledev_list.adv_report[dev_index].ADV_Data.beacon_name); /* device name */

	char rssi_str[20];  // Enough to hold "-128" to "127" plus null terminator
	//char rssi_bar[5];
	int8_t rssi = bledev_list.adv_report[dev_index].rssi;
	sprintf(rssi_str, "%d dBm", rssi);
	//strncat(rssi_str, get_rssi_bar(rssi, rssi_bar), 5);
	lv_table_set_cell_value(table_ptr, 0, 1, rssi_str); /* rssi */
	//lv_table_set_cell_value(table_ptr, 0,1, "RSSI: ▁▃▅▇");

	uint32_t elapsed = bledev_list.ts_devUpdate[dev_index] - start_ms;
	update_rtc_time(&rtc, elapsed);
	format_rtc_time(&rtc, time_str, sizeof(time_str));
	lv_table_set_cell_value(table_ptr, 0, 2, time_str);
	table_ctrl = 0b111;

	//for device 1
	memset(ascii_str, '\0', sizeof(ascii_str));
	for (uint8_t m=0; m<bledev_list.adv_report[dev_index].ADV_Data.sbdt_qty; m++)
	{
		//check sbdt type
		uint8_t sbdt_type;
		sbdt_type = bledev_list.adv_report[dev_index].ADV_Data.sbdt[m].id;
		sbdt_sensor_cat_t sbdt_cat = sbdt_cat_none;

		sbdt_cat = check_sbdt(sbdt_type);
		ptemp = &bledev_list.adv_report[dev_index].ADV_Data.sbdt[m].data[0]; //get sbdt str

		if (sbdt_cat == sbdt_cat_temp_degc){
			lv_table_set_cell_value(table_ptr, 1, 0, ptemp);
			table_ctrl |= (1<<CELL_ROW1_COL0);
		}
		else if (sbdt_cat == sbdt_cat_voltage){
			lv_table_set_cell_value(table_ptr, 1, 1, ptemp);
			table_ctrl |= (1<<CELL_ROW1_COL1);
		}
		else if (sbdt_cat == sbdt_cat_pressure){
			lv_table_set_cell_value(table_ptr, 1, 2, ptemp);
			table_ctrl |= (1<<CELL_ROW1_COL2);
		}
		else if (sbdt_cat == sbdt_cat_accel_xyz){ //particular case when xyz is together
			//process xyz string of type: "-997 mGX 3 mGY 88 mGZ"
			int16_t gx = 0, gy = 0, gz = 0;
			char gx_str[12], gy_str[12], gz_str[12];
			parse_accel_xyz(ptemp, &gx, &gy, &gz);

			sprintf(gx_str, "%i mGX", gx);
			sprintf(gy_str, "%i mGY", gy);
			sprintf(gz_str, "%i mGZ", gz);
			lv_table_set_cell_value(table_ptr, 2, 0, gx_str);
			lv_table_set_cell_value(table_ptr, 2, 1, gy_str);
			lv_table_set_cell_value(table_ptr, 2, 2, gz_str);

			table_ctrl = table_ctrl | (1<<CELL_ROW2_COL0) |
						 (1<<CELL_ROW2_COL1) | (1<<CELL_ROW2_COL2);
		}
		else if (sbdt_cat == sbdt_cat_accel_x){
			lv_table_set_cell_value(table_ptr, 2, 0, ptemp);
			table_ctrl |= (1<<CELL_ROW2_COL0);
		}
		else if (sbdt_cat == sbdt_cat_accel_y){
			lv_table_set_cell_value(table_ptr, 2, 1, ptemp);
			table_ctrl |= (1<<CELL_ROW2_COL1);
		}
		else if (sbdt_cat == sbdt_cat_accel_z){
			lv_table_set_cell_value(table_ptr, 2, 2, ptemp);
			table_ctrl |= (1<<CELL_ROW2_COL2);
		}
		else if (sbdt_cat == sbdt_cat_ascii){
			//if there are more than 1 ascii sbdts, those must be concat.
			ascii_flag = true;
			strncat(ascii_str, ptemp, strlen(ptemp));
		}
		else if (sbdt_cat == sbdt_cat_mag){
			lv_table_set_cell_value(table_ptr, 3, 2, ptemp);
			table_ctrl |= (1<<CELL_ROW3_COL2);
		}
		else {;}
	}

	//display concatenated ascii strings.
	if (ascii_flag){
		lv_table_set_cell_value(table_ptr, 3, 0, ascii_str);
		lv_table_set_cell_value(table_ptr, 3, 1, "");
		table_ctrl |= (1<<CELL_ROW3_COL0);
		table_ctrl |= (1<<CELL_ROW3_COL1);

		ascii_flag = false;
	}

	//clear table cells that were not updated.
	clear_lvgl_table(table_ptr, table_ctrl);

}


void RAW_table_cell_update(lv_obj_t *table_ptr, uint8_t upd)
{
	uint8_t dev_index;

	//update main raw table index
	dev_index = (uint8_t)(upd - 1);

	lv_table_set_cell_value(table_ptr, 0, 0,
			bledev_list.adv_report[dev_index].ADV_Data.beacon_name); /* device name */

	char rssi_str[8];  // Enough to hold "-128" to "127" plus null terminator
	sprintf(rssi_str, "%d dBm", bledev_list.adv_report[dev_index].rssi);
	lv_table_set_cell_value(table_ptr, 0, 1, rssi_str); /* rssi */

	uint32_t elapsed = bledev_list.ts_devUpdate[dev_index] - start_ms;
	update_rtc_time(&rtc, elapsed);
	format_rtc_time(&rtc, time_str, sizeof(time_str));
	lv_table_set_cell_value(table_ptr, 0, 2, time_str);

	memset(strHCI, 0, sizeof(strHCI));
	char temp[100];

	snprintf(temp, sizeof(temp), "%x %x %x %x %x %x ",
			bledev_list.adv_report[dev_index].bd_addr[0],
			bledev_list.adv_report[dev_index].bd_addr[1],
			bledev_list.adv_report[dev_index].bd_addr[2],
			bledev_list.adv_report[dev_index].bd_addr[3],
			bledev_list.adv_report[dev_index].bd_addr[4],
			bledev_list.adv_report[dev_index].bd_addr[5]);
	strncat(strHCI, temp, sizeof(temp));

	for (uint8_t m=0; m<bledev_list.adv_report[dev_index].data_length; m++){
		uint8_t byte = bledev_list.adv_report[dev_index].data[m];
		snprintf(temp, sizeof(temp), "%x ", byte);
		strncat(strHCI, temp, strlen(temp));
	}


	lv_table_set_cell_value(table_ptr, 1, 1, "");
	lv_table_set_cell_value(table_ptr, 1, 2, "");
	lv_table_set_cell_value(table_ptr, 1, 0, strHCI);

	//re-draw merge cells.
	lv_obj_invalidate(table_ptr);

}

/*
void get_rssi_bar(int8_t rssi, char *out) {
	// Normalize RSSI to 0–4 levels
	int8_t level;
    if (rssi <= -100) level = 0;
    else if (rssi >= -30) level = 4;
    else level = (rssi + 100) / 17;

    // Step symbols from low to high
    const char *steps[5] = { '▁', '▃', '▅', '▇', '█' };

    // Fill output with appropriate steps
    for (uint8_t i = 0; i < 4; i++) {
    	if (i < level)
    		out[i] = steps[i];
    	else
    		out[i] = ' ';
    }
    out[4] = '\0'; // Null-terminate the string
}
*/
