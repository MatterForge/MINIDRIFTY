# MINIDRIFTY

### Created By: The Matter Forge
#### PROJECT PERIOD: 09/2023 - 12/2023

  <img src="photos/showcase.jpg" width="35%" />
  <img src="photos/showcasenotop.jpg" width="35%" />

---

## Overview

This is a custom 3D Printable FPV RC Drift Car Project that I designed in Fusion 360.
Not only was this a great chance to work with assemblies, but it was also a great chance to combine electronics with 3D printed parts to make something really fun!
I've iterated on this design a few times, but this is The first version that is complete and is fully replicable. 
This was mostly a passion project and a chance to learn more about RC and Arduino control. 
I've also got several videos on my social media page that you can look at about this RC car as well. 

## How It Works

At it's core is an Arduino, and it's driven by a DC motor driver, buck converter, and LIPO battery. 
There's a Fly sky receiver. That is linked to a fly sky transmitter that controls the RC car. 
Essentially the code is for accepting the inputs from the transmitter and commanding the DC motor to move accordingly, as well as the servo for steering. 
It has a MPU accelerometer attached to it which the code reads, determines the angle the car is at and compensates the steering accordingly. 
It can Help with drifting like a normal RC gyro module would do. 

## 3D Model & CAD

This 3D design was created by me in Fusion 360 and the CAD model was derived from sketchs that I drew to map out the sizing of all the components listed above. I used parametric design to handle all of the sizing for the different elements of the RC car assembly.

---
 
### Components
- Arduino Nano
- 6-12V DC Motor
- MG90S Servo 
- BTS7960 DC Motor Driver
- 3S Lipo Battery
- LM2596S Buck Converter
- FlySky reviecer and transmitter
- Lipo Battery Alarm
- 12v 30mm Fan
- Mpu6050
- 2 Position 3P Slide Switch
- XT30 Female Connector
- Dupont Connectors
- 22awg Wire
- 100uf Capacitor

### Hardware

- 6 x 3x6x2.5mm Bearings
- 1 x 3x150mm Steel Rod
### M3
- 300pc M3 Kit
- 8 x 50mm
- 1 x 36mm
- 2 x 30mm
- 2 x 25mm
- 11 x 12mm
- 2 x 10mm
- 3 x 8mm
- 29 Lock Nuts 
- 8 Hex Nuts
- 27 Washers
### M2
- 200pc M2 Kit
- 2 x 6mm

Attribution
The JDM Body used in this project is a remixed version of this original model found here:
https://www.thingiverse.com/thing:3667117
https://www.thingiverse.com/nlaiv/designs
CC BY 4.0 DEED

The body shell is a bit tricky to get right since the mesh that I downloaded was not able to register the trunk area in the slicer after scaling.
I got around this by repairing the mesh for the trunk section (which closed the body post holes) and just drilling out the holes for the body posts afterwards.
