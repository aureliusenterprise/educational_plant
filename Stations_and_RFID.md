# Stations and RFID

The core of this version is the introduction of the two stations for drilling and pressing. Introducing these stations requires more control of the position of a part on the conveyor belt. To accomplish that two IR breakbeam sensors are introduced and placed in the model.

Further, we want to know the unique ID of the part so we can record the quality of the operations performed on the different stations for each part. We attach a RFID tag to each part and install an RFID reader available for Adruino underneath the conveyor belt.

In the following the extended Fischertrwechnik (FT) construction will be documented, as well as the construction of the IR breakbeam sensors as well as the andon lights. Then the wiring is documented and explained. Further the 3D printing of the parts is described. Finally, the code is referenced and the basic working is explained.

## Fischertechnik construction

The construction is based on parts we still had available, thus no special parts were bought. The light barries available from FT where not sufficient precise enough. Therefore, an IR breakbeam sensor was used and a housing was 3d printed to be able to integrate it easily in the FT construction.

### Stations

There are two stations: one for drilling and one for pressing. Both have the same construction, but different heads on the construction. The drill and press are 3d printed and integrated into the model.

The basic mechanism of a station is a construction with a beam, which is lifted up and down via a motor with a excenter wheel. In addition there is a nog wheel and a switch: The switch will be default off. The motor makes a 180 degree turn, then the switch will be triggered. This is the sign that the top point has been reached. fFter the operation is completed, the motor is engaged again. After another 180 degree the switch is released again, which signals the end of the round.


## 3D printing parts

### IR breakbeam sensors

To control the part on the belt to ensure that it stops at the different stations, the light bearier from FT was not responsive enough. Therefore, I used a [IR breakbeam sensor](https://nl.aliexpress.com/item/1005011743122298.html?spm=a2g0o.order_list.order_list_main.5.44bd1802yM8uD3&gatewayAdapt=glo2nld). To be able to integrate it with FT, we desinged a housing for the sensor.

To get there we had multiple iterations 

![first attempt](photos/conveyor_control/first_attempt.png)

The first attempt had the right FT connector, but the sensor did not fit in. Further the gap for the IR sensor was too narrow.

![second attempt](photos/conveyor_control/second_attempt.png)

The second attempt has wider gap for the sensor, however the pin to hold the sensor was at the wrong place.

The third version did the trick!

![third attempt front](photos/conveyor_control/third_attempt_front.png)
![third attempt back](photos/conveyor_control/third_attempt_back.png)
![3d model](photos/conveyor_control/third_attempt_3d_model.png)

The 3d model is availabel [here](3d_models/ir_breakbeam_sensor_housing.stl).


### Andon
An andon light is representing the state of a machine. Usually it has a green light if it is all going fine, a red light if the machine needs attention and a blue light if the machine is waiting.

There is no FT andon light, thus, we design a 3d model to house 3 LEDs in the appropriate colors.

Again the first attemp was not successful. The LEDs did not fit into the spaces foreseen for the LEDs. Further, the walls of the housing were too thick, which was not providing sufficient space for teh wireing.

![first attempt front](photos/andon/first_attempt_front.png)
![first attempt back](photos/andon/first_attempt_back.png)
![first attempt assembly](photos/andon/first_attempt_assembly.png)

The second attempt was successful. You can see the assmbled andon light below as well as the related 3d model.

![second attempt assembled](photos/andon/second_attempt_assembled.png)
![second attempt blue](photos/andon/second_attempt_blue.png)
![second attempt green](photos/andon/second_attempt_green.png)

The 3d model is available [here](3d_models/andon_final.stl). The 3d model is depicted below.
![3d model](photos/andon/3d_model.jpeg)

The colors are having te following meaning:
 - **green**: equipment operating/running
 - **blue**: equipment waiting
 - **red**: alarm on the equipment

The final version with the right cabeling.
![Final version](photos/andon/final_version.png)
This allows easy cabeling to the breadboard.

## Electronical wiring


## Adruino code

### Used Pin mapping

| Function | Pin(s) | Notes |
|---|---|---|
| Serial to Raspberry Pi	 | D0 (RX), D1 (TX)	| Hardware UART |
| LED shift register (74HC595) | D4 (latch), D3 (clock), D2 (data) | |
| Light barrier 1	         | D5	 | Digital input |
| Light barrier 2	         | D6	 | Digital input |
| Light barrier 3	         | D7	 | Digital input |
| RFID  RST	                 | D8	 | |
| Alarm switch 1	         | D9	 |  |
| RFID SDA/SS	             | D10	 | Hardware SPI |
| RFID MOSI	                 | D11	 | Hardware SPI |
| RFID MISO	                 | D12	 | Hardware SPI |
| RFID SCK	                 | D13	 | Hardware SPI |
| Motor-related switch 1	 | A0	 | Digital-read on analog pin |
| Motor-related switch 2	 | A1	 | Digital-read on analog pin |
| Motor-related switch 3	 | A2	 | Digital-read on analog pin |
| Start button	             | A3	 | Digital-read on analog pin |
| Alarm switch 2	         | A4	 | Digital-read on analog pin |
| Alarm switch 3	         | A5	 | Digital-read on analog pin |

The LEDs and the motors are controlled via LED shift register. This will require 2 74HC595 chips.


### RFID Module

![RFID Module](images/rfid_module.png)

RFID module requires a library. The library is available at *adruino/rfid.zip* .