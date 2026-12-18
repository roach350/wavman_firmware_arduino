#include "Arduino.h"
#ifndef WAVMAN_H
#define WAVMAN_H



// KEYPAD DEFINITIONS
//port A
#define SW_ROW_A A0
#define SW_ROW_B 42
#define SW_ROW_C A3

#define SW_COL_A 35
#define SW_COL_B 13 //mapped
#define SW_COL_C 36
#define SW_COL_D 12

// DISPLAY DEFINITIONS

#define DISP_SEG_A 6
#define DISP_SEG_B 7
#define DISP_SEG_C 20
#define DISP_SEG_D 21
#define DISP_SEG_E 26
#define DISP_SEG_F 27
#define DISP_SEG_G 44
#define DISP_SEG_DOT 45

//port B
#define DISP_SEL_A A1
#define DISP_SEL_B A2
#define DISP_SEL_C 30
#define DISP_SEL_D 31


typedef struct wavman{

	uint8_t PAGE_M, PAGE_P, TRACK_FF, TRACK_RW;
	uint8_t TAB_M, TAB_P, PLAY_PAUSE, TRACK_RPT;
	uint8_t PLYLST_RNDM, DISP_VIEW, STOP, ALPHA;



} wavman_buttons_t;



// KEYPAD FUNCTIONS
int8_t scan_keypad_get_row(uint8_t col);
void keypad_clear_cols(uint8_t exception);
void init_buttons();
void scan_keypad_full(wavman_buttons_t *buttons);





// DISPLAY FUNCTIONS

void display_write_char(char c);
void switch_display(uint8_t disp);
void zero_displays();
void init_displays();
void wavman_display_string(const char* str, uint8_t *disp_sel);


#endif
