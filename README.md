# AquaFeed — IoT-Based Automatic Fish Feeder

An ESP32-based fish feeder with Telegram control, real-time clock scheduling, and a custom 3D-printed rotary dispenser.

Developed as a two-person microcontroller project in June 2025. The prototype was demonstrated on physical hardware using the `Iwak_bot` Telegram bot.

![AquaFeed prototype with Telegram control](assets/prototype.jpg)

## Overview

AquaFeed automates portion-based fish feeding. A stepper motor rotates a segmented dispenser, releasing pellets into a container. Users can feed fish remotely through Telegram or let the DS3231 real-time clock trigger the configured feeding times.

The firmware tracks up to nine feeding operations per refill cycle and sends a notification when the configured capacity is reached.

## Features

- Remote manual feeding and status updates over Wi-Fi via Telegram.
- Three daily feeding times using a DS3231 real-time clock.
- Automatic scheduling can be enabled or disabled through Telegram.
- Nine-operation feeding limit, with refill notification and counter reset.
- Chat ID authorization for control commands.
- Custom 3D-printed rotary dispenser and mounting bracket.

## System architecture

```mermaid
flowchart LR
    Phone[Telegram user] <-->|Commands and notifications| Bot[Telegram Bot API]
    Bot <-->|Wi-Fi| ESP[ESP32 DevKit V1]
    RTC[DS3231 RTC] -->|I2C time| ESP
    ESP -->|GPIO control| Driver[ULN2003 driver]
    Driver --> Motor[28BYJ-48 stepper]
    Motor --> Wheel[3D-printed dispenser]
    Wheel --> Pellets[Fish food]
```

## Hardware

| Component | Purpose |
| --- | --- |
| DOIT ESP32 DEVKIT V1 | Main controller and Wi-Fi connection |
| DS3231 RTC module | Local date and time for automatic feeding |
| 28BYJ-48 stepper motor | Rotates the portion dispenser |
| ULN2003 driver board | Controls the four stepper motor inputs |
| 3D-printed wheel and bracket | Holds and dispenses pellets |
| Perfboard, jumper wires, USB power bank | Assembly and power during demonstration |

<table>
  <tr>
    <td width="50%"><img src="assets/3d-printed-dispenser.jpg" alt="Close-up of the printed rotary dispenser" width="100%"></td>
    <td width="50%"><img src="assets/electronics.jpg" alt="ESP32, RTC and stepper driver on perfboard" width="100%"></td>
  </tr>
  <tr>
    <td>3D-printed portion dispenser</td>
    <td>Controller, RTC and motor driver</td>
  </tr>
</table>

Detailed GPIO connections, operating logic and mechanical observations are available in the [technical documentation](docs/technical-details.md).

## Telegram commands

| Command | Function |
| --- | --- |
| `/start` | Display the available commands |
| `/feed` | Dispense one portion manually |
| `/status` | Display completed feeds out of nine |
| `/infojadwal` | Display automatic feeding times |
| `/matikanjadwal` | Disable automatic feeding |
| `/aktifkanjadwal` | Enable automatic feeding |
| `/reset` | Set the feeding counter to zero after refilling |

The recorded demonstration used 08:00, 14:00 and 00:05 as scheduled times. They can be changed in the firmware through `jadwalJam` and `jadwalMenit`.

## Demonstration

![A manual feeding operation on the real prototype](assets/manual-feeding.gif)

Sending `/feed` triggers the dispenser, increments the counter, and returns a confirmation. The animation is extracted from the original project footage.

| Scenario | Observed result |
| --- | --- |
| Two manual feeds followed by `/status` | Counter displayed 2 of 9 |
| Ninth and tenth manual feed requests | Ninth feed completed, stock limit notification appeared, tenth request was refused |
| `/reset` followed by `/status` | Counter returned to 0 of 9 |
| Disable and enable schedule | Both state changes confirmed by the bot |
| Automatic feed at 00:05 | Feed count and successful scheduled feed reported |

<p align="center">
  <img src="assets/telegram-feed-status.jpg" alt="Manual feed and status Telegram messages" width="23%">
  <img src="assets/telegram-stock-limit.jpg" alt="Stock limit after the ninth feed" width="23%">
  <img src="assets/telegram-reset.jpg" alt="Counter reset demonstration" width="23%">
  <img src="assets/telegram-schedule.jpg" alt="Automatic feed at 00:05" width="23%">
</p>

[View the full demonstration still](assets/demo.jpg) · [Schedule toggle screenshot](assets/telegram-schedule-toggle.jpg)

## Getting started

1. Install Arduino IDE and the ESP32 board package. Select **DOIT ESP32 DEVKIT V1**.
2. Install these libraries using Library Manager: `UniversalTelegramBot`, `ArduinoJson`, `Stepper`, and `RTClib` (including its Adafruit BusIO dependency).
3. Assemble the circuit using the [pin mapping](docs/technical-details.md#gpio-mapping).
4. Create a Telegram bot using BotFather and obtain its bot token and your authorized chat ID.
5. Copy `firmware/IWAKPEYEK/secrets.example.h` to `secrets.h` in the same folder. Enter your own Wi-Fi credentials, bot token and chat ID.
6. If necessary, upload [setting_rtc.ino](firmware/setting_rtc/setting_rtc.ino) once to initialize the RTC to the current local time. Check Serial Monitor at 115200 baud.
7. Open [IWAKPEYEK.ino](firmware/IWAKPEYEK/IWAKPEYEK.ino), verify and upload it. Then start a private conversation with the bot and send `/start`.
8. Check the dispensing alignment with the empty mechanism, load the portions, and test `/feed`, `/status` and the configured schedule.

The demonstration firmware is a historical prototype. It keeps the feeding count in RAM, estimates remaining stock from completed feed operations and uses `client.setInsecure()` for its Telegram TLS connection. For real aquarium use, establish the correct RTC time, calibrate the quantity and verify connectivity and reliable motor operation. See [technical details](docs/technical-details.md#prototype-behavior-and-limitations).

## Repository contents

```text
firmware/
  IWAKPEYEK/          Arduino sketch recovered from the IDE recording
  IWAKPEYEK_cached/   Original cached build variant with RTC debug logging
  setting_rtc/        Recovered RTC initialization utility
assets/               Original prototype stills and demonstration animation
docs/                 Hardware, operation and recovery evidence
```

## Project recovery

The main firmware was transcribed from the June 2025 Arduino IDE screen recording and cross-checked against the surviving local Arduino compilation cache. Historical credentials were replaced with a private configuration header. The photographs and demonstration screenshots were taken from the actual project recordings.

All three recovered sketches were successfully compiled to object files using the ESP32 Xtensa toolchain and installed Arduino libraries. The historic prototype videos provide device demonstration evidence. A fresh full firmware link, upload and hardware test remain unverified.

See the [recovery notes (Bahasa Indonesia)](docs/recovery-notes.md) for source timestamps, verified behaviors, differences between the firmware versions, and remaining documentation gaps.

## Credits

Original project designed and built collaboratively by two team members. June 2025.
