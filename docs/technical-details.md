# Technical details

## Firmware configuration

| Parameter | Recovered value | Meaning |
| --- | --- | --- |
| MCU board | DOIT ESP32 DEVKIT V1 | Board shown in Arduino IDE 2.3.6 |
| Serial baud | 115200 | Diagnostic output |
| `stepsPerRevolution` | 2048 | Stepper configuration |
| `myStepper.setSpeed()` | 15 rpm | Configured motor speed |
| `myStepper.step()` | 220 | Motor steps per feed request (nominally about 38.7° using 2048 steps per revolution) |
| `maksimalMakan` | 9 | Feed operations allowed per refill cycle |
| `jadwalJam` | `{8, 14, 0}` | Scheduled hours |
| `jadwalMenit` | `{0, 0, 5}` | Scheduled minutes |
| `aktifJadwalOtomatis` | `true` | Schedule enabled on startup |
| Telegram polling | `millis() - lastCheck > 1000` | Poll interval in milliseconds |

## GPIO mapping

The signal mapping below is taken directly from the sketch, including the unusual I2C pin assignment.

| ESP32 | Destination | Firmware evidence |
| --- | --- | --- |
| GPIO 12 | ULN2003 IN1 | `#define IN1 12` |
| GPIO 14 | ULN2003 IN2 | `#define IN2 14` |
| GPIO 27 | ULN2003 IN3 | `#define IN3 27` |
| GPIO 26 | ULN2003 IN4 | `#define IN4 26` |
| GPIO 22 | DS3231 SDA | First parameter of `Wire.begin(22, 21)` |
| GPIO 21 | DS3231 SCL | Second parameter of `Wire.begin(22, 21)` |

The Stepper constructor uses the sequence IN1, IN3, IN2, IN4. The 28BYJ-48 motor connects to the ULN2003 motor connector. The recording shows a USB power bank, USB cable and modules on a perfboard. Exact power wiring and component voltage ratings should be checked on the physical modules before recreating the assembly. All connected boards need a suitable supply and common reference ground.

## Control flow

```mermaid
flowchart TD
    Start[Initialize Serial, stepper, Wi-Fi and RTC] --> Time[Read RTC]
    Time --> Schedule{Schedule enabled and time matches?}
    Schedule -->|Yes, first check in this slot| Auto[Automatic feed request]
    Schedule -->|Otherwise| Poll[Poll Telegram about every second]
    Auto --> Stock{Counter below 9?}
    Stock -->|Yes| Motor[Advance stepper 220 steps]
    Stock -->|No| Empty[Notify stock limit]
    Motor --> Count[Increment counter and notify]
    Count --> Poll
    Empty --> Poll
    Poll --> Auth{Message from authorized chat?}
    Auth -->|Yes| Command[Process feed, status, schedule or reset]
    Auth -->|No| Deny[Reject unauthorized message]
    Command --> Time
    Deny --> Time
```

The same feed function is used by manual and automatic commands. It sends the current count after a motor movement and an additional empty-stock message when the count reaches nine. Automatic mode tracks whether each time slot has already been processed while the RTC minute matches.

## Mechanical design

- A white circular wheel holds individual portions of pellets in radial compartments.
- A central shaft couples the wheel to the stepper motor. As the wheel rotates, a compartment reaches a cutout and the pellets fall into the green container below.
- A printed rectangular housing and angled bracket support the assembly at the container edge.
- The prototype is demonstrated with two pellets in many of the compartments and nine counted feeds per refill cycle.

![Dispenser detail](../assets/3d-printed-dispenser.jpg)

The photographs show the actual geometry. Dimensions, filament type, print settings, original CAD and STL files could not be recovered from the surviving evidence.

## Software dependencies

The recovered build cache identifies ESP32 Arduino core **3.2.0** and the board FQBN `esp32:esp32:esp32doit-devkit-v1`.

| Library | Version installed on the recovery machine |
| --- | --- |
| UniversalTelegramBot | 1.3.0 |
| ArduinoJson | 7.4.1 |
| RTClib | 2.1.4 |
| Stepper | 1.1.3 |
| Adafruit BusIO | 1.17.4 |

WiFi, WiFiClientSecure and Wire are provided by the ESP32 board package. The library versions above are from the local installation at recovery time. Exact versions at the original demonstration date are unavailable.

## Prototype behavior and limitations

- The stock indicator is based on the number of feeding operations. There is no pellet level or jam sensor in the recovered program.
- The counter and scheduling flags are held in RAM, so a device restart resets them. `/reset` only resets the count and does not reposition the motor or refill the physical compartments.
- The device waits for Wi-Fi during startup. RTC initialization failure stops the program and is reported in Serial Monitor.
- The original sketch expects that the RTC has already been set. The recovered `setting_rtc` utility initializes it separately, and should be replaced with the main firmware immediately afterward.
- The sketch calls `client.setInsecure()` to connect to Telegram. Proper TLS certificate validation and persistent stock tracking would be needed for a hardened deployment.
- The restored sketch preserves the demonstrated behavior, including its original polling and time-slot logic. The firmware was recovered from historical recordings and a compiled cache. Retesting on the physical prototype is required before operating unattended.
