//MAJOR TODO s:
/*
	-Make it smart enough to figure out how long the pattern should be (may
	or may not be feasible...)
	
	-Gross use of magic numbers, change to #defines, etc.

	-Maybe some higher level functionality would be good. I.E. line
	drawing, etc...

	-Consider removing debug functions from led_write (seems to be working
	just fine)

	-Can't keep using the name pattern for the array. To use in code,
	arrays must have unique names
*/


#include <stdio.h>
#include <inttypes.h>

#define T_GS 		17 //period of grayscale cycle in ms
#define TIME		32  //length of pattern in grayscale cycles
#define NUM_TLC		2  //number of TLCs chained together

void led_write(uint8_t led, int brightness, int time);
int delay_cycles(int t);
void export_results(void);

uint8_t pattern[TIME][24*NUM_TLC];

int time_ref = 0; 

FILE *ofp;

int main(void)
{
	//Insert work here...
	for (int i = 0; i < 16; ++i) {
		led_write(i, 4095, 33);
		led_write(31-i, 4095, 33);
		time_ref += delay_cycles(33);
	}
	for (int i = 15; i >= 0; --i) {
		led_write(i, 4095, 33);
		led_write(31-i, 4095, 33);
		time_ref += delay_cycles(33);
	}

	export_results();

	return 0;
}

//Most fundamental tool for building patterns is ability to write individual
//LED brightness for variable length of time.
void led_write(uint8_t led, int brightness, int time)
{
	//Saves the time for use as reference
	int current_time = time_ref;

	//n is the contiguous byte belonging to the LED - see notebook
	uint8_t n = (2*led) - (led/2);

	for (; time_ref < current_time + delay_cycles(time); ++time_ref) {
		
		//If led is 0 or even
		if ((led & 1) == 0) {
			pattern[time_ref][n] = brightness >> 4; //Full byte
			pattern[time_ref][n+1] |= ((brightness & 0x00F) << 4); //Nibble
		}

		else {
			pattern[time_ref][n-1] |= ((brightness & 0xF00) >> 8); //Nibble
			pattern[time_ref][n] = brightness & 0xFF; //Full byte
		}
	}
	//Restores the time, so it can be manually changed as needed.
	//Otherwise, it will be impossible to turn on multiple lights simultaneously.
	time_ref = current_time;
}

//Takes t in ms
int delay_cycles(int t)
{
	return(t/T_GS);
}

void export_results(void)
{
	//Export the results
	ofp = fopen("patterns.h", "w");
	fprintf(ofp, "uint8_t pattern[32][48] = {\n\t\t\t  ");

	for (int t = 1; t < TIME; ++t) {



		fprintf(ofp, "{");
		for(int i = 0; i < 24; ++i) {
			fprintf(ofp, "%3d, ", pattern[t][i]);
		}

		fprintf(ofp, "\n\t\t\t   ");

		if (t == (TIME - 1)) {

			for(int i = 24; i < 48-1; ++i) {
				fprintf(ofp, "%3d, ", pattern[t][i]);
			}

			fprintf(ofp, "%3d}}\n\t\t\t  ", pattern[t][47]);
		}

		else {

			for(int i = 24; i < 48-1; ++i) {
				fprintf(ofp, "%3d, ", pattern[t][i]);
			}

			fprintf(ofp, "%3d},\n\t\t\t  ", pattern[t][47]);
		}
	}
	

	fclose(ofp);
}
