# Conveyor and Feeder

Controlling the converyor belt and the feeder is the first big step in our project. 

The fucntionality of this implementation can be described as follows:
 1. Wait for pressing the START button
 1. Clean the conveyor belt by running it for 5 seconds
 1. Release a block from the feeder
 1. Transport the block over the conveyor belt
 1. Reset the program to wait for the next press of the START button

In the following the Fischertechnik construction is documented. Then the wiring is documented and explained. Further the 3D printing of the parts is described. Finally, the code is referenced and the basic working is explained.

The result can be seen in a video. Clicke the image below to watch the video.

[![Watch the video](photos/plant/feeder/youtube_still.png)](https://www.youtube.com/watch?v=86bPoy0CpNw)

## Fischertechnik construction

The construction is based on parts we still had available, thus no special parts were bought. Further, we were more interested in the functionality than the appeal of the installation, thus bear with us ;-)

### Conveyor belt

The conveyor belt is a simple chain connected to a motor. We first had small tracks on it, but we were not managing to time control the motors sufficiently tight to always line up the parts and the tracks, thus we removed the tracks. They were not necessary for the transport functionality. In the photos you see already IR break beam sensors, which will be explained in the next phase of this project.

![plant 1](photos/plant/conveyor/plant1.png)
![plant 2](photos/plant/conveyor/plant2.png)
![plant 3](photos/plant/conveyor/plant3.png)
![plant 4](photos/plant/conveyor/plant4.png)
![plant 5](photos/plant/conveyor/plant5.png)

### Vertical feeder

Coming up with the feeder was a real challenge as described in a [linkedin post](https://lnkd.in/p/e6x9qWsH).
The solution is a vertical feeder, which an excenter wheel as a lever to push out the parts. 

![feeder 1](photos/plant/feeder/feeder_1.png)
![feeder 2](photos/plant/feeder/feeder_2.png)
![feeder 3](photos/plant/feeder/feeder_3.png)
![feeder 4](photos/plant/feeder/feeder_4.png)
![feeder 5](photos/plant/feeder/feeder_5.png)
![feeder 6](photos/plant/feeder/feeder_6.png)
![feeder 7](photos/plant/feeder/feeder_7.png)
![feeder 8](photos/plant/feeder/feeder_8.png)


## Electronical wiring

The electronical wiring at the moment is a mess, because everything is setup on a breadboard. In addition I am using a power supply from Fischertechnik (FT) and a Fischertechnik breadboard. To link the FT cables and the breadboard connectors, we added the connectors to the FT connectors like adding a second cable. This way we were able to connect a FT switch via a FT breadboard to the breadboard and then to the Adruino.

I tried to capture the cabling plan in KiCad. The related files are in folder *cabeling/conveyor and feeder/*. I also created images of the cabeling which are in the same folder.

The first diagram shows the basic setup of having a Adruino Uno, a feeder component and conveyor component. In each component ports are names, which are used in the corresponding detailed views. In the port name I added the Adruino pin if applicable. In addition this diagram shows the start switch, which is connected to A4.

![cabeling overview](cabeling/conveyor_and_feeder/overview.png)

Thus the feeder switch is connected to A5, while the motor is controlled by D12. For the conveyor the motor is controlled by D11 and the two IR breakbeam sensors are for a later state, and not discussed nor used yet, so feel free to leave them out for now.

The resulting cabling on the feeder is depicted below.

![feeder details](cabeling/conveyor_and_feeder/feeder_details.png)

And here the cabeling for the conveyor. 

![convecor details](cabeling/conveyor_and_feeder/conveyor_details.png)

It is important to separate the power supply for the control and the power supply for the motors. Motors are controlled via relays. Switches use the control power supply.

Be aware that the relay depicted in the two detailed diagrams are actually the same physical relay. As a relay I am using an **ELEGOO 4 Channel DC 5V Relay Module with Opto Coupling for Arduino UNO R3**. There is no corresponding component in KiCad, thus I used a comparable symbol.

![Relay](/images/relay.jpg)

## 3D printing parts

First we designed the parts to be a little bit higher than a gray building block, but the same length as such a buildign block. When building the feeder it turned out that the blocks representing our parts have to be a little bit smaller (ca 2mm) to make them move freely in the vertical feeder.

![Bock and part](photos/plant/feeder/part_and_block.png)

We are printing the parts in a Bamboo P1S with PAL in different colors. The model is available at [3d_models/part.stl](3d_models/part.stl) .


## Adruino code

The relevant code is [converyorbelt_and_feeder.ino](adruino/conveyerbelt_and_feeder/conveyorbelt_and_feeder.ino) .

The code is based on an event driven approach. Every loop run the state of the system is checked and dependent of the system state the action varies. That's why in the loop function is a big switch statement checking for the cuurrent state and dependening on the state call a function. 

### Hardware / Pin Configuration

| Define | Pin | Mode | Purpose |
|---|---|---|---|
| `CONVEYOR_PIN` | 11 (digital) | `OUTPUT` | Drives the conveyor motor (active-**LOW**) |
| `FEEDER_PIN` | 12 (digital) | `OUTPUT` | Drives the feeder motor (active-**LOW**) |
| `SENSORPIN1` | 4 (digital) | `INPUT` | Light barrier 1 (currently unused in logic) |
| `SENSORPIN2` | 5 (digital) | `INPUT` | Light barrier 2 (currently unused in logic) |
| `SENSORPIN3` | A5 (analog) | `INPUT_PULLUP` | Feeder position sensor/switch |
| `START_PIN` | A4 (analog) | `INPUT_PULLUP` | Start button |

**Notes:**
- `CONVEYOR_PIN` and `FEEDER_PIN` are wired **active-LOW**: `LOW` = motor ON/running, `HIGH` = motor OFF. Both are set `HIGH` (off) at startup.
- `SENSORPIN3` and `START_PIN` use internal pull-ups and are read with `analogRead()` even though they're logically digital switches — the code interprets the raw ADC value against a threshold (`600`) rather than using `digitalRead()`.

### Logical flow

Each function implements a certain functionality for a specific state. Each function checks sensors, controls motors and determines whether a state change is required and to which state to change. The diagram below displays the different state changes which are implemented in the code.

```mermaid
flowchart TD
    start(("  ")) --> A
    A[NOT_STARTED] -->|Wait for START button| B
    B[START] -->|Empty belt| C
    C[FEED_START] -->|After 1 seconds| D
    D[FEED_RUN] -->|Wait for FEEDER_PIN is HIGH| E
    E[TRANSPORT_START] -->|After 1 seconds| F
    F[TRANSPORT_RUN] -->|After 5 seconds| A    
```

Here as a list the different states and their meaning.
| State constant | Value | Meaning |
|---|---|---|
| `NOT_STARTED` | 0 | Idle, waiting for start button |
| `START` | 1 | Start triggered, belt is being emptied |
| `FEED_START` | 10 | Feeder motor is engaging |
| `FEED_RUN` | 11 | Feeder running, waiting for sensor to clear |
| `TRANSPORT1` | 20 | Conveyor running (phase 1 of transport) |
| `TRANSPORT_START` | 21 | Conveyor transport just started, timer armed |
| `DRILL` | 30 | *Defined but not implemented* |
| `TRANSPORT2` | 40 | *Defined but not handled in `loop()`* |
| `PRESS` | 50 | *Defined but not implemented* |
| `TRANSPORT3` | 60 | *Defined but not handled in `loop()`* |

### Function Reference

#### `void setup()`
Configures pin modes, starts serial communication at 9600 baud, and sets both the conveyor and feeder outputs `HIGH` (off), since they are active-LOW.

#### `bool check_start()`
Reads `START_PIN` via `analogRead()`. If the value is below `600` (button pressed, pulled low), returns `START` (`1`); otherwise returns `NOT_STARTED` (`0`).

#### `void empty_belt()`
Runs the conveyor for a fixed **5 seconds** (blocking `delay(5000)`) to clear the belt before the cycle starts, then turns it off.

### `int op_feed()`
Handles the feeder sequence using a **non-blocking timer**:
- If `state == FEED_START`: engages the feeder (`FEEDER_PIN` → `LOW`), records `startTime = millis()`, and transitions to `FEED_RUN`.
- On every call, computes `elapsed = millis() - startTime`.
- Once **both** conditions are met — `SENSORPIN3` reading `> 600` **and** `elapsed >= 1000` ms — the feeder is turned off (`HIGH`) and the state moves to `TRANSPORT_START`.
- Always prints the current sensor reading and state to Serial (unconditionally, not gated by `DEBUG`).

**Avoiding a blocking-delay approach:** rather than pausing execution with `delay(1000)` while the feeder disengages from its home switch, this version arms a timestamp when entering `FEED_START` and keeps checking the elapsed time on every subsequent call while still in `FEED_RUN`. This means the feeder sensor is polled continuously during that first second (instead of being ignored during a blocking delay), but a state transition only becomes possible once both the sensor and time conditions are true. Note that `elapsed` is computed against the same `startTime` used later in `op_transport()`, so `startTime` is re-armed there once transport begins.

#### `int op_transport()`
Handles the conveyor transport timing:
- On entry (`state == TRANSPORT_START`): starts the conveyor (`LOW`) and records `startTime = millis()`.
- Every call: computes `elapsed = millis() - startTime`.
- Once `elapsed >= 5000` ms: stops the conveyor (`HIGH`) and returns `NOT_STARTED`, ending the cycle.
- Until then, returns `TRANSPORT1` to keep looping in the transport phase.

#### `void loop()`
A `switch` on `state` dispatches to the appropriate handler:
- `NOT_STARTED` → `check_start()`
- `START` → `empty_belt()`, then unconditionally moves to `FEED_START`
- `FEED_START` / `FEED_RUN` → `op_feed()`
- `TRANSPORT_START` / `TRANSPORT1` / `TRANSPORT2` / `TRANSPORT3` → `op_transport()` (though only `TRANSPORT_START`/`TRANSPORT1` are ever actually produced by the code)