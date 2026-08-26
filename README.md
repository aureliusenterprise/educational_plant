![Educational plant with feeder, drill and stamp station](images/factory_cartoon_1400x675@2x.png)

# Educational Plant
This repo contains all material required for the construction of a Fischer Technik educational plant. It is based on a construction of a plants, an adruino for the control as well as several sensors and components. The model also requires to 3D print some parts to complete the build up.

## Motivation
Summer break means time for a fun project with my 14-year-old son! 🚀

This time, we decided to learn how to use our new 3D printer while also exploring the world of controlling physical processes. So, we’re building a little educational production plant!
The setup is simple: a feeder adds parts to a conveyor belt, which moves them through two workstations:
🔩 One for drilling
🔨 One for stamping

The entire plant is built using Fischertechnik parts that I still had from my youth — parts that have been sitting around for decades! 😄
The motors and lights are controlled by an Arduino Uno. And, as with any real engineering project, we quickly ran into a few challenges.

- The old Fischertechnik switches and light sensors weren’t precise enough to provide reliable input to the controller — perhaps partly due to their age. So, we started experimenting with off-the-shelf components such as IR light barriers as input sensors.

- We also discovered that the Fischertechnik components and the Arduino/sensors operate at different voltage levels. To bridge that gap, we used Arduino-compatible relays to control the plant's components safely.

- And then came the really fun part: integrating electronics and sensors into a model built from Fischertechnik. We designed and printed custom parts to mount sensors and connect everything together. This gave us a great opportunity to learn more about 3D modelling, 3D printing, tolerances, and the challenges of making printed parts fit together with existing mechanical components.

It has turned into a fantastic combination of mechanical engineering, electronics, programming, and 3D design — with plenty of trial and error along the way. And most importantly, we're learning and having fun together! 👨‍👦
I’ll publish the code, documentation, 3D models, and images in a public GitHub repository once the project is ready.

# Versions

Here the different versions described in the linkedin posts are described. Each version description explains in detail which artifatcs are required for this specific version.

- Version 1: [Conveyor and feeder](docs/Conveyor_and_feeder.md)


# Organization of the Repo
The different folders contain different artifacts:
- 3d_models: contains the STL files, which you can use to print the parts on your 3D printer. We were using a Bamboo P1S.
- adruino: different versions of the adruino code. In this readme file and in the linkedin posts the versions are referenced.
- images: images used in the readme and the linkedin posts.
- photos: photos in a reduced resolution to be suitable for the documentation.

# Linkedin Posts
- [summer project](https://lnkd.in/p/eNejgyrU)
- [AI for mechanical design](https://lnkd.in/p/e6x9qWsH)

# Additional Resources

## Used Hardware
- [IR breakbeam sensor](https://nl.aliexpress.com/item/1005011743122298.html?spm=a2g0o.order_list.order_list_main.5.44bd1802yM8uD3&gatewayAdapt=glo2nld)
- ELEGOO 4 Channel DC 5V Relay Module with Opto Coupling for Arduino UNO R3


## Light barrier:

- [blog post](https://learn.adafruit.com/ir-breakbeam-sensors/arduino) to setup a basic light barrier with IR breakbeam sensors
- [base 3D model](https://www.printables.com/model/865571-fischertechnik-statikstein-replacement#preview.file.SBiQk) with a fischertechnik connector used as a basis to house the IR beambreak sensor


