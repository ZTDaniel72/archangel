# Archangel

Archangel is an RC aircraft, that is designed to be efficient, and innovative.
It includes a 3D-printed airframe, a CUSTOM MADE ESP32 flight controller, and many more electric parts, discussed below.
The roadmap includes an FPV camera and more sensors with larger range, so that one day, this could stay in the air for 24 hours. But we are quite far from that right now lol.
I am building this because I love aviation and aeronautical engineering and I aspire to be one someday.
My goal is to get into TU Delft, in the Netherlands.

## Demo

You can view my current demo video of Archangel here: https://cdn.hackclub.com/019f95ba-6a67-7db4-b9ad-c386e46a12a5/arc_prev.mp4

## Features

The original plan was:
Milestone 1: manual RC flight, custom firmware pass-through, failsafe, dual rates
Milestone 2: auto-level stabilization (MPU6500 + PID), SD flight logging
Milestone 3: altitude hold (BMP280), FPV camera
Wel shall see how far in we get, I think we can achieve all, but if not, milestone 2 will for sure be completed.

What I have achieved so far:
Milestone 1: Done in theory. The whole aircraft's firmware is now completely maual-flight ready, I built the custom firmware, with the failsafe.
Milestone 2: Fully done. The plane can now stabilize on its own. It is now permanently written in that when someone lets go of the sticks, it levels out. SD flight logging has also been achieved,
both on the computer and the airplane's side. With this, we can analyze crash data (hopefully we dont have to) and improve our systems.
Milestone 3: Barometric altitude sensing and logging has been achieved, with the current plane being able to sense and act upon barometric changes, with the most vertical oscillation being +-10 centimetres. Improving that can only be done with the barometer switched out, because its noise ceiling is around +-10cm.

Other additions, which I made along the way:
1. LoRa long-range telemetry. With this, and an SF9-SF12, ranges can now reach up to 10km, with minimal signal loss. Without SF9-SF12, it drops to roughly 5km. I will test it later though.
2. A ground bridge receiver for the LoRa, so we can get all of the live data instantly on the comuputer, therefore allowing us to view the plane's features, and status in real time,
while it is still in the air.
3. WiFi live telemetry. I used the integrated WiFi feature of the ESP32s, and with this, we can join the ESP's WiFi network, and view the live, real time telemetry data on our mobile devices as well!
4. Python ground station dashboard. I also added a pretty UI for all of this data, so we can view what the plane is doing in real time and we can actually understand it loll.
5. An RGB status LED. It shows the status of our board, without having to connect it to the computer.

## Design

- Wingspan: ~110 cm, chord 17 cm (airfoil is a variation of this: http://airfoiltools.com/airfoil/details?airfoil=naca2412-il)
- Wing printed in 11 modules on a Bambu Lab P1S (25.6 cm bed), joined on a 12 mm carbon spar
- Ailerons: Incorporated into the wing structure
- Motor: Surpass Hobby C2836 1120KV, 3S, 9x6 prop
- CAD source: `cad/` (committed work-in-progress each session)

## Pictures
Current state as of 07.24:

![Fuselage](docs/fuselage0724.png)

![V-tail mount](docs/vtail0724.png)

![Wing preview](docs/wtip0724.png)

![LoRa](docs/loramodule.jpg)

![LoRa](docs/cables.jpeg)

## Firmware

Custom flight controller on ESP32 (Arduino framework). Source in repo root.
Requires the ESP32Servo library.
SD card reader
LoRa long range telemetry chip + antenna (need LoRa installed).
The SD + LoRa + WiFi + ground station are all in communication with each other.

## Steps to Reproduce

Start with printing the airframe. It it important that you use a LW material, like LW-ASA, which I am using for most of this print. The parts that arent LW-ASA are because that it simply doesnt have the precise properties
as other materials, such as PETG. i am printing the aileron wing structure in PETG for example. The entire wing consists of 11 pieces total. This is all for structural integrity.
The fuselage prints as circular segments split to fit the bed, each ending in a sleeve that slides into the next; walls run 1–1.2mm through the skin and thicken to 3mm at the joints,
the nose ring, and the wing saddle, which print in other materials for stiffness.
The two V-tail panels are NACA 0009, single-wall, solid only at the root tongue, and the motor firewall prints in ASA or PA6-CF at high density with the C2836 bolt circle and a built-in 2° down / 2° right thrust offset.
For early flights, treat the winglets as optional swap-ons.


Assemble from the spar outward. Thread the carbon spar setup through all wing modules, epoxy them to each other and to the spar.
Glue the fuselage segments at their sleeves and use acetone to bond them together chemically
Print the firewall with the nose, but with two separate materials, and bolt the motor down over washers.
Plug each V-tail panel into its angled root slot at a 105–110° included angle, epoxy them, and check by eye that both sit at identical incidence and dead parallel to the fuselage centreline.


Build the electronics as one stack. On perfboard, solder the ESP32 together with the MPU6500+BMP280 on I2C, the microSD module, a 10k/2.2k divider off the battery for voltage sensing, and the RGB status LED behind 220Ω resistors.
Fit four servos: two ailerons in the outer wing segments, two ruddervators at the tail,each driving its surface through an arm, short pushrod and control horn, hinged with a little hole in the part that the horn pushes and then put a little rod of metal in the hole and tie it to the servo horn; no printed gears anywhere.
Run the receiver into the ESP32's input pins, the output pins out to the four servos and the ESC, and the ESC to the motor and battery through an XT60. Mount the battery on a tray that slides fore and aft, since that slide is how you'll trim the balance.


Flash the firmware last. Open the sketch in the Arduino IDE, install ESP32Servo, pick your board, and set every pin in config.h to match how you actually wired it.
V-Tail mixer: each ruddervator is elevator plus-or-minus rudder, verify the signs on the bench both surfaces up means nose-up, a rudder input sends them opposite ways.
Then bench-test with the propeller removed, always: confirm the sticks move the right surfaces the right way, kill the transmitter to proe the failsafe cuts throttle and centres everything, and confirm the motor spins the correct direction, swapping any two motor wires if it doesn't.
Finish with balance and the maiden flight. Slide the battery until the CG sits about 30% of the chord back from the leading edge, erring nose-heavy.
set aileron and ruddervator throws to ±15–20°, weigh the aircraft aiming under about 900g, then hand-launch it level and firm at roughly two-thirds throttle in calm air over an open field, well 
clear of people and within local rules. Trim for hands-off level flight on the gentle rate before you go exploring the sport rate.

## Safety notes

<!-- Required by shipping guide. Keep and expand these: -->
- LiPo batteries: charge only on a balance charger, never unattended, store at storage voltage
- Printing: LW-PLA and PLA soften around 55–60°C, so never leave the airframe in a hot car; structural parts near the motor are printed in ASA or PA6-CF for exactly this reason.
- Arming: always connect the flight battery last, with the throttle already at zero and the transmitter on first; disconnect the battery before doing anything near the prop.
- ALL bench tests are done with the propeller removed
- Electrical: the ESC's BEC powers the electronics, so don't back-feed a second power source; insulate solder joints with heat-shrink, and check for shorts before the first power-up.
- Failsafe check: Do a test to see if the failsafe actually triggers when going out of range
- Failsafe: on signal loss the firmware cuts throttle and centers surfaces
- Fly only in open areas away from people, per local (Hungarian/EU) drone regulations

## Credits

- Airfoil profile imported from airfoiltools.com (http://airfoiltools.com/airfoil/details?airfoil=naca2412-il)
- Everything else (airframe CAD, firmware, electronics integration): me
