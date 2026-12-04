# Moka: a tiny ritual

An Arduino prototype that recreates the ritual of making coffee with a moka pot: you put it on the stove, you wait, and you know when the coffee is ready. Made for the Tiny Rituals brief (EDT26, Interaction Design, Malmö University).

Press the button when you light the fire. The ring of light fills one LED at a time, flickering like a flame, in silence. When the coffee is ready the object starts to bubble and the ring turns from orange to deep red, calling you back until you press the button again to turn off the fire.

Demo video: https://drive.google.com/file/d/1r5PGqihxot1x4CCZk2c-cg3IAhqX5BBF/view?usp=drive_link

## The ritual

1. **Press**: you light the fire and start the wait.
2. **Wait**: the ring fills one LED at a time. Each LED has its own brightness and the ones already on flicker. No sound.
3. **Gurgle**: the moka is ready. Bubbling sound that gets higher, longer and closer together, and the ring turns deep red.
4. **Press again**: you turn off the fire and the red fades out. The ritual is complete.

If the ritual is skipped (you press the button and forget the pot), the object keeps calling you back until you press the button.

## Hardware

- Arduino Nano 33 BLE Sense Rev1
- NeoPixel ring (16 LEDs, 4 pins: 5V, GND, DI, DO)
- Button
- Piezo buzzer module (3 pins: -, middle, S)
- Breadboard and jumper wires
- No resistors needed

## Wiring

| Part | Pin on the part | Nano pin |
|---|---|---|
| NeoPixel ring | 5V | 3V3 |
| NeoPixel ring | GND | GND |
| NeoPixel ring | DI | D6 |
| NeoPixel ring | DO | not connected |
| Button | one leg | D2 |
| Button | diagonal leg | GND |
| Piezo module | S | D5 |
| Piezo module | - | GND |

Notes:
- The button uses `INPUT_PULLUP`, so it needs no external resistor.
- The ring is powered from 3V3 at low brightness, because the 5V pin (VUSB) does not supply power on this board by default.
- Check the labels printed on the board, not only a diagram, when finding pins.

## Setup

1. Install the Arduino IDE.
2. In Boards Manager, install **Arduino Mbed OS Nano Boards**.
3. In Library Manager, install **Adafruit NeoPixel**.
4. Open `moka_ritual/moka_ritual.ino`, select **Arduino Nano 33 BLE** and the right port, then upload.

## Settings you can change

In `moka_ritual.ino`:

- `NUM_PIXELS`: the number of LEDs on your ring.
- `WAIT_SECONDS`: the wait. It is 30 seconds for testing. Measure your own moka and put the real time here.
- `ALARM_SECONDS`: how long the bubbling and red take to reach their maximum.

## Design choices

- **One LED at a time**: time becomes visible without counting seconds or looking at a phone.
- **Random brightness and flicker**: a fire is never even, and I did not want a progress bar.
- **Silent wait**: the quiet moment in the morning, in between.
- **Bubbling instead of a beep**: a beep is an alarm, a gurgle is similar to the moka.
- **Growing red and sound**: the piezo cannot change its volume, so the sound feels louder by getting higher, longer and denser.

## Ideas for later

- Test with a real moka on the stove.
- Use the onboard microphone to hear the real gurgle.
- Add a potentiometer to set the time for different moka sizes.

## Author

Barbara Melloni
