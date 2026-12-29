# Archangel

A 3D-printed V-tail aircraft with a flight controller I designed, soldered and programmed myself.

![Archangel in CAD](docs/fuselage0724.png)

I built it because I love aviation and want to become an aeronautical engineer. It also took me to Hack Club's Horizons Arcana hackathon in Singapore. The long-term dream is an aircraft that stays in the air for 24 hours. I'm quite far from that right now.

**Status:** finished and assembled, and the electronics work on the bench. It hasn't flown yet.

[Watch the demo](https://cdn.hackclub.com/019f95ba-6a67-7db4-b9ad-c386e46a12a5/arc_prev.mp4) · [Read the build journal](JOURNAL.md) · [Wiring guide](docs/WIRING.md) · [Parts and prices](BOM.csv)

## What it does
| | |
|---|---|
| **Levels itself** | Let go of the sticks and it comes back to level (MPU6500 sensor and a PID loop) |
| **Failsafe** | If the radio signal is lost, the motor stops and the control surfaces centre |
| **Black box** | Roll, pitch, height, throttle and signal, saved to an SD card ten times a second |
| **Long-range telemetry** | A LoRa radio sends live data to a second ESP32 on the ground. It should reach several kilometres; I haven't measured it yet |
| **Phone view** | Join the plane's own Wi-Fi and see its attitude live |
| **Height** | Measured with a BMP280, accurate to about 10 cm on the bench |

Ideas for later: holding its height by itself, and an FPV camera.

## The aircraft
- Wingspan about 110 cm, chord 17 cm, airfoil based on the [NACA 2412](http://airfoiltools.com/airfoil/details?airfoil=naca2412-il)
- Wing in 11 printed pieces on a carbon spar, made on a Bambu Lab P1S
- The servos are hidden inside the wing, so nothing sticks out into the air
- V-tail: two surfaces do the work of both elevator and rudder, and the firmware mixes them
- Motor: Surpass Hobby C2836 1120KV, 3S battery, 9x6 propeller

| V-tail | Wing tip |
|---|---|
| ![V-tail mount](docs/vtail0724.png) | ![Wing tip](docs/wtip0724.png) |

## What's where
| Folder | What's in it |
|---|---|
| [`firmware/archangel`](firmware/archangel) | The flight controller (ESP32, Arduino) |
| [`firmware/ground_bridge`](firmware/ground_bridge) | The receiver on the ground (a second ESP32) |
| [`ground_station`](ground_station) | The dashboard on the computer (Python) |
| [`cad`](cad) | Every part as a STEP file |

## Load the firmware
1. In the Arduino IDE, install the libraries **ESP32Servo**, **LoRa** (Sandeep Mistry) and **Adafruit BMP280**.
2. In `firmware/archangel`, copy `secrets.example.h` to `secrets.h` and choose your own Wi-Fi password.
3. Check that every pin in `config.h` matches your wiring.
4. Open `archangel.ino`, pick your board and upload.

The latest version compiles, but its last changes haven't been tried on the real board. Test it without the propeller first.

For the dashboard: `pip install pyserial`, then `python ground_station/bench_ui.py`.

## Build it
**Print.** Most of the airframe is light foaming filament (LW-ASA). The aileron section is PETG and the motor mount ASA or PA6-CF, because those parts have to be stiff. Fuselage walls are 1 to 1.2 mm, and 3 mm at the joints, the nose ring and the wing saddle. The tail panels are NACA 0009, one wall thick, solid only at the root. The motor mount tilts the motor 2° down and 2° right.

**Assemble** from the spar outward. Slide the wing pieces onto the spar and epoxy them. Join the fuselage at its sleeves with acetone, bolt the motor on, and glue in the tail panels at 105 to 110° to each other. Check by eye that both sit at the same angle.

**Electronics.** On one perfboard: the ESP32, the MPU6500 and BMP280 on I2C, the SD card module, a 10k/2.2k divider that measures the battery, and the RGB status light behind 220 Ω resistors. Two servos go in the outer wing and two in the tail. The battery sits on a tray that slides, which is how you set the balance.

**Before the first flight.** Take the propeller off and test everything: do the right surfaces move the right way, does switching the transmitter off stop the motor, does the motor turn the right way? Then balance it about 30% of the chord behind the leading edge, a little nose-heavy rather than tail-heavy.

## Safety
- **Every bench test is done without the propeller.**
- Transmitter on first, throttle at zero, flight battery last. Unplug the battery before touching anything near the propeller.
- Test the failsafe before every flying day.
- Charge LiPo batteries on a balance charger, never alone, and store them at storage voltage.
- The speed controller powers the electronics, so never connect a second supply. Insulate the solder joints and check for shorts before the first power-up.
- Don't leave the airframe in a hot car: light PLA goes soft at about 55 °C.
- Fly only in open areas away from people, and follow the Hungarian and EU drone rules.

## Credits
The airfoil comes from [airfoiltools.com](http://airfoiltools.com/airfoil/details?airfoil=naca2412-il). The CAD, the firmware and the electronics are mine.
