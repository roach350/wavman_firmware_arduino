/*
	WAVMAN Arduino Firmware
	alpha
*/

#include <wavman.h>

#include <SD.h>
#include <ArduinoSound.h>

#define MAIN_LOOP_TIME 10
#define SLOW_LOOP_TIME 250
#define INDEX_DISP_TIME 1000

#define DEBOUNCE 200
#define DISPLAY_ADVANCE 1000
#define SD_CS 2
#define INDEX_FILENAME "INDEX.TXT" //all songs are stored in a simple `\n` delineated list that is referenced during track selection


SDWaveFile waveFile;


/* WAVMAN HARDWARE*/
wavman_buttons_t buttons;
char wavman_button_buffer[5];
char display_buffer[4];
uint8_t disp_sel;
unsigned long loop_time;
unsigned long slow_loop_time;
unsigned long display_time;
unsigned long wavman_debounce;
unsigned long index_disp_time;

/* WAVMAN PLAYBACK*/

unsigned long index_ptr;
uint16_t song_count;
uint16_t current_track_index;
char current_track_filename[12];

uint16_t current_track_time;



void index_store(){
	char working_song_name[16];
	File song_index_ptr; //a handle to 
	File song_ptr, dir_ptr;
	/* Write Index*/

	//open file
	song_count = 0;
	if (SD.exists(INDEX_FILENAME)){
		SerialUSB.println("Index Found, clearing");
		SD.remove(INDEX_FILENAME);
	}

	//song_ptr.close();
	song_index_ptr = SD.open(INDEX_FILENAME, FILE_WRITE);
	SerialUSB.print("Opening for writing: ");
	SerialUSB.println((song_index_ptr.name()));
	song_index_ptr.close();

	dir_ptr = SD.open("/");
	song_ptr = dir_ptr.openNextFile();
	index_ptr = 0;
	while(true){
		memset(working_song_name, 0, 16);
		strncpy(working_song_name, song_ptr.name(), 16);
		SerialUSB.println(working_song_name);
		SerialUSB.println(index_ptr);

		song_index_ptr = SD.open(INDEX_FILENAME, FILE_WRITE);
		song_index_ptr.seek(index_ptr);
		if (strncmp(INDEX_FILENAME, working_song_name, 9) != 0){
			song_count++;
			//song_index_ptr.println(working_song_name);
			song_index_ptr.seek(index_ptr);
			song_index_ptr.write(working_song_name, strlen(working_song_name));
			index_ptr += strlen(working_song_name);
			//SerialUSB.print("Attempting to seek");
			song_index_ptr.seek(index_ptr);

			song_index_ptr.write("\n", 1);
			index_ptr += 1;

		}
		song_index_ptr.close();
		//song_ptr = SD.open(working_song_name);
		song_ptr = dir_ptr.openNextFile();
		if (!song_ptr){
			song_ptr.close();
			break;
		}    
		//song_ptr.close();

		delay(10);

	}
	SerialUSB.print("Closing: ");
	SerialUSB.println(song_index_ptr.name());
	song_index_ptr.close();

}



void wavman_display(){

	wavman_display_string(display_buffer, &disp_sel);

}


void wavman_playback_time(char *disp_buffer, uint16_t time){
	uint8_t m, s;
	s = time % 60;
	m = time / 60;
	memset(disp_buffer, '0', 4);
	snprintf(disp_buffer, 5, "%02d%02d", m, s);


	//strncpy(disp_buffer, "7777", 4);
}

void wavman_playback_index(char *disp_buffer, uint16_t index){
	memset(disp_buffer, '0', 4);
	snprintf(disp_buffer, 5, "%04d", index);
}


void wavman_button_print(wavman_buttons_t *buttons, char *buffer){
	if (buttons->TRACK_RW){	
		strncpy(buffer, "0001", 4);	
	}
	if (buttons->TRACK_FF){	
		strncpy(buffer, "0002", 4);	
	}


	if (buttons->PLAY_PAUSE){	
		strncpy(buffer, "0003", 4);	
	}
	if (buttons->STOP){	
		strncpy(buffer, "0004", 4);	
	}
	if (buttons->PAGE_M){	
		strncpy(buffer, "0005", 4);	
	}

	if (buttons->PAGE_P){	
		strncpy(buffer, "0006", 4);	
	}

	if (buttons->TAB_M){	
		strncpy(buffer, "0007", 4);	
	}

	if (buttons->TAB_P){	
		strncpy(buffer, "0008", 4);	
	}

	if (buttons->TRACK_RPT){	
		strncpy(buffer, "0009", 4);	
	}

	if (buttons->PLYLST_RNDM){	
		strncpy(buffer, "0010", 4);	
	}
	if (buttons->DISP_VIEW){	
		strncpy(buffer, "0011", 4);	
	}

	if (buttons->ALPHA){	
		strncpy(buffer, "0012", 4);	
	}



}

void get_track_from_index(char *filename, uint8_t len, uint16_t index){
	char track_name[10]; //temp filename
	char c = 0;
	memset(track_name, 0, 10);


	File index_ptr;
	index_ptr = SD.open(INDEX_FILENAME, FILE_WRITE);
	index_ptr.seek(0);

	for (uint16_t i = 0; i < index; i++){

		while(1){
			c = index_ptr.read();
			if (c == '\n'){
				break;
			}

		}

	}
	// we are now at the file name of interest
	uint8_t temp_index = 0;
	while(1){
		c = index_ptr.read();
		if (c == '\n'){
			break;
		}    
		track_name[temp_index] = c;
		temp_index++;

	}
	memset(filename, 0, len);
	strncpy(filename, track_name, 10);

	SerialUSB.println(track_name);

	index_ptr.close();


}


void setup() {
	strncpy(display_buffer, "8888", 4);	//power on display test

	init_buttons(); //wavman init buttons
	init_buttons();
	init_displays();
	disp_sel = 0;
	//wavman_display_string(display_buffer, &disp_sel);


	memset(wavman_button_buffer, 0 , 5);
	// Open serial communications and wait for port to open:
	SerialUSB.begin(9600);
	//delay(3000);
	//Setup SD
	if (!SD.begin(SD_CS)) {
		SerialUSB.println("SD initialization failed!");
		return;
	}

	index_store();
	SerialUSB.print("TRACK COUNT: ");
	SerialUSB.println(song_count);
	current_track_index = 0;

	get_track_from_index(current_track_filename, 12, current_track_index);


	//get_track_from_index(wavman_button_buffer, 3);

	//SerialUSB.println("initialization done.");

	// create a SDWaveFile
	waveFile = SDWaveFile(current_track_filename);

	// check if the WaveFile is valid
	if (!waveFile) {
		SerialUSB.println("wave file is invalid!");
		while (1); // do nothing
	}

	// adjust the playback volume
	AudioOutI2S.volume(20);

	// check if the I2S output can play the wave file
	if (!AudioOutI2S.canPlay(waveFile)) {
		SerialUSB.println("unable to play wave file using I2S!");
		while (1); // do nothing
	}

	// start playback
	SerialUSB.println("starting playback");
	AudioOutI2S.play(waveFile);

	loop_time = millis();
	slow_loop_time = millis();
	wavman_debounce = millis();
	display_time = micros();
	index_disp_time = 0;
}






void loop() {

	if (micros() - display_time > DISPLAY_ADVANCE){
		display_time = micros();
		wavman_display();
		//Serial.println(disp_sel);

	}

	//slow loop
	if (millis() - slow_loop_time > SLOW_LOOP_TIME){

		slow_loop_time = millis();

		if (index_disp_time > 0){
			wavman_playback_index(display_buffer, current_track_index);

		}

		if (AudioOutI2S.isPlaying()){
			current_track_time = waveFile.currentTime();
			if (index_disp_time == 0){
				wavman_playback_time(display_buffer, current_track_time);
			}
		}else{
			strncpy(display_buffer, "----", 4);
		}

	}



	// fast loop
	if (millis() - loop_time > MAIN_LOOP_TIME){
		loop_time = millis();
		scan_keypad_full(&buttons);
		//wavman_button_print(&buttons, wavman_button_buffer);
		//SerialUSB.println(wavman_button_buffer);

		if (index_disp_time > 0){
			index_disp_time -= MAIN_LOOP_TIME;
		}

		//show time when switching track

		/* Buttons*/
		if (buttons.STOP && (millis() - wavman_debounce > DEBOUNCE)){
			wavman_debounce = millis();

			index_disp_time = INDEX_DISP_TIME;
			if (AudioOutI2S.isPlaying()){
				AudioOutI2S.pause();
			}else{
				AudioOutI2S.resume();
			}

		}
		//prev track

		if (buttons.TRACK_RPT && (millis() - wavman_debounce > DEBOUNCE)){
			SerialUSB.println("PREV. TRACK");
			wavman_debounce = millis();

			index_disp_time = INDEX_DISP_TIME;
			if (current_track_index > 0){
				current_track_index--;

			}else{       
				current_track_index = 0;
			}
			AudioOutI2S.stop();
			get_track_from_index(current_track_filename, 12, current_track_index);
			waveFile = SDWaveFile(current_track_filename);
			AudioOutI2S.play(waveFile);
		}
		//skip track
		if (buttons.PLAY_PAUSE && (millis() - wavman_debounce > DEBOUNCE)){
			SerialUSB.println("NEXT TRACK");
			wavman_debounce = millis();

			index_disp_time = INDEX_DISP_TIME;
			if (current_track_index < song_count - 1){
				AudioOutI2S.stop();
				current_track_index++;
				get_track_from_index(current_track_filename, 12, current_track_index);
				waveFile = SDWaveFile(current_track_filename);
				AudioOutI2S.play(waveFile);
			}
		}




	}


}
