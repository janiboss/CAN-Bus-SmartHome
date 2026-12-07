---
title: "CAN-Bus SmartHome"
github: "https://github.com/janiboss/CAN-Bus-SmartHome"
description: "I design my own PCBs, which are all interconnected via a CAN bus to form a smart home network, allowing for centralized control of everything."
created_at: "2026-12-07"
total_time: "34h 30m"
---

# December 7, 2026: The Beginning

First I planned the Project. I wrote down the requirements and what purpose it should have. 
I came to the conlcusion, that I want to have a wired SmartHome Grid. I dont want to do it wirelessly, because I dont want to flood my WIFI with thousands of requests per hour and the grid shouldnt collapse if the Internet is down. I still want to control my House then. 

I did a bit of researching and found out that cars use something called CAN-Bus for communication between devices. Instead of having hundret wires going to one Motherboard, all the devices share one cable going around like a bus. Each device can send and recive messages with their IDs, so its perfect for my purpose. One big cable going all around my room and my devices can talk to one another. 

To really control everything I plan to build custom PCBs for all my apliances, starting with outlets to trigger them On or Off. 
The Plan: Building the Motherboard, thats connected to the Bus and talks to the others and then building the individuel modules for each device, because an outlet or TV arent the same.

To really get startet I read dosens of articles by Engeniers on how to use these technologies. 

![](https://fabricate.hackclub-assets.com/586a4b75d7ff2628152399695558c5b6fe2e450ad0e56a4d677d30503815f62e/image-png/image.png)

**Total time spent: 5h**

# December 7, 2026: KiCad Schematic 

The second step in this big pile of work was to finaly start with the Motherboard. I decided to go with the ESP32-S2 Mini developer board as the brain for each board, as it has preinstalled features for CAN-Technology. 

First I startet with making my own symbol and footprint for the ESP, cause after searching for a long time I came to the conclusion that on the internet nothing is free or right.
After that it was a fairly quick progress. It took me nealry 8 hours making that first version schmetatic. Fair to say that I'm new to KiCad so I had to learn all the mechanics first, so it took a bit longer than it should have. 

The Board contains now 8 Inputs:
-+24V
-GND
-CANH
-CANL
-+3V3
-Switch1
-Switch2
-Switch3

Besides that, it contains a 5V-Converter Unit, the CAN-Transceiver unit and a ID System with a Dip-Switch to manually give each board a ID with the binary system, with that the first Bus can take up to 255 devices, which would be more than enough for my room.
![](https://fabricate.hackclub-assets.com/cd6b374e2a835add878ba8d27504517bf7104bcc8dffdd670b2a4dc6ac9982b3/image-png/image.png)

**Total time spent: 8h**

# December 7, 2026: Routed the PCB

After nearly quitting because I didnt know routing PCBs was such a pain I finished finally with the first prototype. 
Ladies and Gentleman I present to you Motherboard V1:
![](https://fabricate.hackclub-assets.com/74835b93bd06c10feffb9f9ad3d8522dc7407ae09eff77a0581f6c6bf87a124f/image-png/image.png)
The main problem was the size. For the Board to fit in the opening of an outlet it had to be really small and that made the routing really difficult. I had to use both sides of the board to pack everythin clean togehter. 
My two arch enemies are now Designrules (DRC) and DIP-Switches. The ports are to close to another.
But I think for the first Version it looks great. Testing will show if it not only looks good, but works good. Time will show if it was the staggering 11 hours total work worth it or if it the time was better spend watching Netflix and just going with 20$ Smart Outlets from Amazon.

**Total time spent: 11h**

# December 7, 2026: Making the BOM

After making the schematic and first PCB Design I had to make a BOM and that the point where I came across Hackclub FABRICATE. I heard from Hackclub before on social media but didnt really participate in anything, but now I think it's worth a shot.
Anyways, back to the BOM. A research later and a filled Browser history I opened Excel and put everything togehter neatly. 
![](https://fabricate.hackclub-assets.com/c163241084aa8960bfb19145838ab6c815e95008d135fcbbdc0ec5b783ca0f9e/image-png/image.png)

**Total time spent: 2h 30m**

# December 7, 2026: Writing the code

The final and hardest task, was to write the firmware. ~500 lines later and I think it's finished. Included are functions for talking over the Bus, the board getting its ID and all standart functions of this project, which are too many to go in detail here. 
![](https://fabricate.hackclub-assets.com/da83927620fca8fc9430507bb2c7643532b0f38731d221baf935f4949f5c6d19/image-png/image.png)

**Total time spent: 8h**
