# Smoke Detection Alarm System

An Arduino Uno educational prototype combining two analog gas-sensor channels, a character LCD, visual indicators and an audible warning output. The firmware demonstrates deterministic threshold-based decision-making and serial diagnostics.

![Assembled prototype](media/photos/assembled-prototype.webp)

## Portfolio highlights

- **Embedded systems:** two analog sensor inputs, deterministic alarm logic, I²C LCD and serial diagnostics.
- **Electrical interfacing:** visual and audible indicators with documented wiring and power considerations.
- **Verification:** all seven host-side logic cases passed, and [Arduino Uno compilation passed](https://github.com/hamzaalyasin99-bit/smoke-detection-alarm-system/actions/runs/50499308201) on the existing firmware.
- **Documentation:** privacy-edited technical report, prototype photos and a silent demonstration. This is an educational prototype, not certified life-safety equipment.

## Operation

- MQ-2 and MQ-7 analog outputs are sampled every 300 ms.
- Either channel reaching 400 raw ADC counts activates the red LED and buzzer.
- Both channels below 400 restore the green LED and clear the alarm.
- The 16 × 2 I²C LCD displays both readings and status; the serial interface logs readings at 9600 baud.
- The corrected firmware uses fixed-width LCD rows and preserves the original pin assignments and threshold logic.

| Normal state | Alarm state |
| --- | --- |
| ![Normal](media/photos/normal-operation.webp) | ![Alarm](media/photos/alarm-operation.webp) |
| Green indicator; both inputs below 400 | Red indicator; MQ-2 input above 400 |

[Watch the silent alarm-to-normal recovery demonstration](media/demo/alarm-recovery-silent.mp4). This is an edited excerpt of the prototype recording, not a measured response-time test.

## Hardware

| Device | Arduino Uno connection |
| --- | --- |
| MQ-2 analog output | A0 |
| MQ-7 analog output | A1 |
| 16 × 2 I²C LCD | SDA A4, SCL A5; address 0x27 |
| Green LED | D8 |
| Red LED | D12 |
| Buzzer / driver signal | D6 |

Use appropriate power supplies, common ground, current-limiting resistors for the LEDs and a suitable buzzer driver if required. Verify the actual module specifications and wiring before applying power.

## Firmware

Open [smoke_detection_alarm.ino](firmware/smoke_detection_alarm/smoke_detection_alarm.ino) in Arduino IDE, select Arduino Uno, and install the LiquidCrystal I2C library (with the `init()` and `backlight()` API). Alternatively, the repository's [compile workflow](.github/workflows/arduino-verify.yml) builds for Arduino Uno using Arduino CLI.

The supplied design uses a 1500 Hz tone, so the corrected sketch defaults to passive-buzzer mode. Actual buzzer type has not been independently verified; the `ACTIVE_BUZZER` constant supports an active-high DC buzzer/driver if confirmed.

## Documentation and evidence

- [Privacy-edited technical report (PDF)](docs/Smoke_Detection_Alarm_System_Anonymized.pdf)
- [Engineering and verification notes](docs/verification.md)
- [Hardware and operating photographs](media/photos/)
- [Silent demonstration](media/demo/alarm-recovery-silent.mp4)

The PDF preserves the original experimental report and historical code listing, including its limitations. The standalone Arduino sketch is the corrected version to use.

## Limitations

This prototype compares uncalibrated sensor outputs, not measured gas concentrations. The threshold is not a validated safety limit. MQ-7 heater cycling, calibration, sensor fault detection, buzzer hardware and acoustic performance require separate verification. The two-second startup message is not sensor stabilization. Normal status only means both raw ADC readings are below the experimental threshold.

**Educational prototype only. Do not use it instead of certified smoke, combustible-gas or carbon monoxide alarms.** See the [EPA guidance on low-cost air monitors](https://www.epa.gov/indoor-air-quality-iaq/low-cost-air-pollution-monitors-and-indoor-air-quality).
