#include "wavman.h"
#include "Arduino.h"
void init_buttons(){

	pinMode(SW_COL_A, OUTPUT);
	pinMode(SW_COL_B, OUTPUT);
	pinMode(SW_COL_C, OUTPUT);
	pinMode(SW_COL_D, OUTPUT);

	pinMode(SW_ROW_A, INPUT);
	pinMode(SW_ROW_B, INPUT);
	pinMode(SW_ROW_C, INPUT);

	digitalWrite(SW_COL_A, LOW);
	digitalWrite(SW_COL_B, LOW);
	digitalWrite(SW_COL_C, LOW);
	digitalWrite(SW_COL_D, LOW);

}


void keypad_clear_cols(uint8_t exception){

	if (exception != SW_COL_A){
		digitalWrite(SW_COL_A, LOW);
	}
	if (exception != SW_COL_B){
		digitalWrite(SW_COL_B, LOW);
	}
	if (exception != SW_COL_C){
		digitalWrite(SW_COL_C, LOW);
	}	
	if (exception != SW_COL_D){
		digitalWrite(SW_COL_D, LOW);
	}

}


int8_t scan_keypad_get_row(uint8_t col){
	// send col get row
	int8_t row = -1;



	digitalWrite(col, HIGH);

	if(digitalRead(SW_ROW_A)){
		row = SW_ROW_A;
	}

	if(digitalRead(SW_ROW_B)){
		row = SW_ROW_B;
	}
	
	if(digitalRead(SW_ROW_C)){
		row = SW_ROW_C;
	}
	digitalWrite(col, LOW);
	return row;
}


void init_displays(){

	/* display setup */

//disable swclk and swdio
	PORT->Group[PORTA].PINCFG[30].bit.PMUXEN = 0; // Disable peripheral mux on PA30
   	PORT->Group[PORTA].PINCFG[31].bit.PMUXEN = 0; //PA31

	//PORT->Group[PORTA].OUTSET.reg = (1 << 30);	
	//PORT->Group[PORTA].OUTSET.reg = (1 << 31);	

	PORT->Group[PORTA].DIRSET.reg = (1 << 30);
	PORT->Group[PORTA].DIRSET.reg = (1 << 31);
	
	//declare

	pinMode(DISP_SEG_A, OUTPUT);
	pinMode(DISP_SEG_B, OUTPUT);
	pinMode(DISP_SEG_C, OUTPUT);
	pinMode(DISP_SEG_D, OUTPUT);
	pinMode(DISP_SEG_E, OUTPUT);
	pinMode(DISP_SEG_F, OUTPUT);
	//pinMode(DISP_SEG_G, OUTPUT);
	//pinMode(DISP_SEG_DOT, OUTPUT);

	pinMode(DISP_SEL_A, OUTPUT);
	pinMode(DISP_SEL_B, OUTPUT);
	pinMode(DISP_SEL_C, OUTPUT);
	pinMode(DISP_SEL_D, OUTPUT);

}
void zero_displays(){

	digitalWrite(DISP_SEG_A, LOW);
	digitalWrite(DISP_SEG_B, LOW);
	digitalWrite(DISP_SEG_C, LOW);
	digitalWrite(DISP_SEG_D, LOW);
	digitalWrite(DISP_SEG_E, LOW);
	digitalWrite(DISP_SEG_F, LOW);
	//digitalWrite(DISP_SEG_G, LOW);
	//digitalWrite(DISP_SEG_DOT, LOW);

	PORT->Group[PORTA].OUTCLR.reg = (1 << 30);
	PORT->Group[PORTA].OUTCLR.reg = (1 << 31);

	digitalWrite(DISP_SEL_A, LOW);
	digitalWrite(DISP_SEL_C, LOW);
	digitalWrite(DISP_SEL_B, LOW);
	digitalWrite(DISP_SEL_D, LOW);

}

void switch_display(uint8_t disp){

	//zero
	digitalWrite(DISP_SEL_A, LOW);
	digitalWrite(DISP_SEL_B, LOW);
	digitalWrite(DISP_SEL_C, LOW);
	digitalWrite(DISP_SEL_D, LOW);



	switch (disp){
		case 0:
			digitalWrite(DISP_SEL_A, HIGH);
			break;

		case 1:
			digitalWrite(DISP_SEL_B, HIGH);
			break;

		case 2:
			digitalWrite(DISP_SEL_C, HIGH);
			break;

		case 3:
			digitalWrite(DISP_SEL_D, HIGH);
			break;
	}

}


void display_write_char(char c){
	switch(c){
		case '1': // B, C
			digitalWrite(DISP_SEG_B, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);

			break;
		
		case '2': // A, B, G, E, D

			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			PORT->Group[PORTA].OUTSET.reg = (1 << 30);
			digitalWrite(DISP_SEG_E, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);

			break;

		case '3': // A, B, G, C, D
			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			PORT->Group[PORTA].OUTSET.reg = (1 << 30);
			digitalWrite(DISP_SEG_C, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);


			break;

		case '4': // F, B, G, C


			digitalWrite(DISP_SEG_F, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G
			digitalWrite(DISP_SEG_C, HIGH);

			break;

		case '5': // AFGCD


			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_F, HIGH);
                        PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G
			digitalWrite(DISP_SEG_C, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);

			break;


		case '6': // AFGEDC



			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_F, HIGH);
                        PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G
			digitalWrite(DISP_SEG_E, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);

			break;

		case '7': // ABC

			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);

			break;

		case '8': // ABCDEFG

			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);
			digitalWrite(DISP_SEG_E, HIGH);
			digitalWrite(DISP_SEG_F, HIGH);
                        PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G

			break;


		case '9': // ABCFG

			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);
			digitalWrite(DISP_SEG_F, HIGH);
                        PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G
			break;


		case '0': // A, B, C, D, E, F


			digitalWrite(DISP_SEG_A, HIGH);
			digitalWrite(DISP_SEG_B, HIGH);
			digitalWrite(DISP_SEG_C, HIGH);
			digitalWrite(DISP_SEG_D, HIGH);
			digitalWrite(DISP_SEG_E, HIGH);
			digitalWrite(DISP_SEG_F, HIGH);

			break;

		case '-':
			PORT->Group[PORTA].OUTSET.reg = (1 << 30); //G
			break;		

		/*
		case 'a': // ABFBEC
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_A); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_B); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_C); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_G); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_F); 
			break;
		case 'b': // ECDGF
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_F); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_C); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_D); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_G); 
			break;

		case 'c': // AFED
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_A); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_F); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_D); 
			break;

		case 'd': // EGCB
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_B); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_G); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_C); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_D); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			break;

		case 'e': // AFGED
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_A); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_F); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_G); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_D); 
			break;
		case 'f': // AFGE
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_A); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_F); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_G); 
			PORT->Group[HAL_GPIO_PORTA].OUTSET.reg = (1 << DISP_SEG_E); 
			break;



			*/


	}

}



void wavman_display_string(const char* str, uint8_t* disp_sel){

	zero_displays();
	switch_display(*disp_sel);
	switch(*disp_sel){
		case 0:
			display_write_char(str[0]);
			break;

		case 1:

			display_write_char(str[1]);
			break;

		case 2:
	
			display_write_char(str[2]);
			break;

		case 3:

			display_write_char(str[3]);
			break;
				
	}

	if ((*disp_sel) == 3){
			(*disp_sel) = 0;
		}else{
			(*disp_sel) ++;
	}

}


void scan_keypad_full(wavman_buttons_t *buttons){

	//zero out, probably a better way to do it using unions or something
	buttons->PAGE_M = 0; buttons->PAGE_P = 0; buttons->TRACK_FF = 0; buttons->TRACK_RW = 0;
	buttons->TAB_M = 0; buttons->TAB_P = 0; buttons->PLAY_PAUSE = 0; buttons->TRACK_RPT = 0;
	buttons->PLYLST_RNDM = 0; buttons->DISP_VIEW = 0; buttons->STOP = 0; buttons->ALPHA = 0;

	int8_t col_a_read, col_b_read, col_c_read, col_d_read;
	
	col_a_read = scan_keypad_get_row(SW_COL_A);
	col_b_read = scan_keypad_get_row(SW_COL_B);
	col_c_read = scan_keypad_get_row(SW_COL_C);
	col_d_read = scan_keypad_get_row(SW_COL_D);
	
	switch(col_a_read){
		case SW_ROW_A:
			buttons->PAGE_M = 1;
			break;
	
		case SW_ROW_B:
			buttons->TAB_M = 1;
			break;
		case SW_ROW_C:
			buttons->PLYLST_RNDM = 1;
			break;
	}
	



	switch(col_b_read){
		case SW_ROW_A:
			buttons->PAGE_P = 1;
			break;
	
		case SW_ROW_B:
			buttons->TAB_P = 1;
			break;
		case SW_ROW_C:
			buttons->DISP_VIEW = 1;
			break;
	}
	

	switch(col_c_read){
		case SW_ROW_A:
			buttons->TRACK_FF = 1;
			break;
	
		case SW_ROW_B:
			buttons->PLAY_PAUSE = 1;
			break;
		case SW_ROW_C:
			buttons->STOP = 1;
			break;
	}
	
	switch(col_d_read){
		case SW_ROW_A:
			buttons->TRACK_RW = 1;
			break;
	
		case SW_ROW_B:
			buttons->TRACK_RPT = 1;
			break;
		case SW_ROW_C:
			buttons->ALPHA = 1;
			break;
	}
	


}

