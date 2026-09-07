# Data collection

The goal is to collect data from the Arduino via serial communication to a Raspberry PI 3. There are two possibilities for enabling this communication: 
 * Software serial via USB cabeling
 * Hard wired serial communication

Since I am programming the Arduino and pushing code using the USB cable, I am going to use the hard wired serial communication. This allows to faster update the Arduino and listen in on the serial exchange bwetween Arduino and Raspberry PI.

## Raspberry PI

To enable the serial communication between Raspberry Pi and Arduino the follwoign cabeling is required:
| Arduino Uno	| Raspberry PI |
|---------------|--------------|
| D1 (TX)	    | RXD (GPIO15 / physical pin 10) |
| D0 (RX)	    | TXD (GPIO14 / physical pin 8) |
| GND	        | GND (any GND pin, e.g. physical pin 6) |

![Raspberry PI 3 GPIO Pinout](images/raspberry_pi_GPIO_pinout.png)