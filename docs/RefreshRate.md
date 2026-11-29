# RefreshRate

## Introduction
The cube refreshes at a rate of roughly 1.2kHz (I.E., the LED drivers finish one complete grayscale cycle every 0.8ms.)

## Details
This is a very high refresh rate when compared with a typical television or other display. The most common value at the time of writing is 60Hz, with some more recent displays moving up to 120Hz. The reason for such a high refresh rate is to take advantage of the brightness resolution possible with the TLC5940.

12 bits of resolution are possible. To move through all 12 bits at a rate of one step per grayscale cycle (the fastest speed at which all possible brightnesses will be used), the total time required at 60Hz would be around 68 seconds (4096 steps multiplied by 16.67ms, the period at 60Hz, for each step). This is far too long to make any interesting use of this feature of the driver. With a refresh rate of 1.2kHz, the time required to move through all possible brightnesses is only 3.3 seconds.

I am not making a claim here that the human eye will notice the difference between using all 12 bits of brightness resolution and using only about 8 bits (at a rate of 60Hz, this would allow for the same 3.3 second time limit for getting through all possible brightnesses.) As this is a personal project, I am not overly concerned about power consumption, and I want to experiment with features and push the ICs to their limits, I have chosen this high refresh rate.
