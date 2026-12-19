# Engineering and verification notes

## Original physical evidence

The supplied report and photographs establish the following visual operating states. Values are raw ADC counts, not ppm.

| Case | MQ-2 | MQ-7 | Observed or predicted state |
| --- | ---: | ---: | --- |
| Normal photograph | 298 | 92 | Green LED; NORMAL |
| Alarm photograph | 414 | 102 | Red LED; GAS HIGH |
| Serial record threshold crossing | 404 → 398 | 90 → 92 | Predicted alarm → normal |
| Standalone MQ-7 alarm | — | — | Not independently observed |

The edited silent video shows a red-to-green indicator transition and the matching LCD status during recovery. No acoustic claim is made from the silent clip.

## Corrected firmware

The single deployable Arduino sketch preserves A0/A1, D8/D12/D6, 0x27, the inclusive OR comparison at 400 ADC counts, the 300 ms update interval and 9600 baud. It fixes the LCD row overflow for every 10-bit ADC value, pads the status row to exactly 16 characters and clarifies the startup message. Passive tone mode remains the default from the supplied report; the hardware's buzzer type must be confirmed.

Expected logic test cases:

| MQ-2 | MQ-7 | Expected |
| ---: | ---: | --- |
| 0 | 0 | Normal |
| 399 | 399 | Normal |
| 400 | 399 | Alarm |
| 399 | 400 | Alarm |
| 400 | 400 | Alarm |
| 1023 | 1023 | Alarm |
| 200 | 180 | Normal (recovery) |

All seven cases passed a host-side C++ test of the actual sketch with simulated Arduino I/O and LCD calls, including 16-character rows, LED/buzzer outputs, and the 300 ms update gate. These are simulated test inputs, not physical gas measurements. See the GitHub Actions workflow for Arduino Uno compilation status. Hardware deployment and calibration of the corrected sketch remain unverified.

## Privacy treatment

The PDF has a new anonymous cover; identity/administrative pages, individual and institutional identifying details in the preface, and document metadata have been removed. The serial screenshot preserves only the ADC records, with the original IDE file title and other interface information removed. Original technical page labels remain for reference. Original source copies were not added.

Selected photographs have descriptive filenames and stripped metadata. Three redundant or less useful supplied photos were omitted. The video is a short, cropped and masked recovery excerpt; the original audio stream and metadata were removed. It is not the entire original recording.

## Engineering limits

This is an educational alarm-logic demonstration, not a certified fire or gas-safety device. Raw ADC counts are not concentrations, and below-threshold readings do not establish that air is safe. Heater operation, stabilization, calibration, buzzer type/current, and sensor-fault behavior need further testing. Do not generate flammable or toxic gas for informal testing.
