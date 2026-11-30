# Demo script

## 45-second simulator demo

| Time | Action | Expected evidence |
|---|---|---|
| 0–5 s | Show the full canvas and six wired peripherals. | FireBeetle C6, OLED, DS3231, microSD, button, buzzer and vibration motor. |
| 5–8 s | Point to the firmware state enum and pin map. | `IDLE`, `DUE`, `CONFIRMED`, `MISSED`; no network calls. |
| 8–13 s | Wait for the first compressed reminder. | OLED shows `DOSE DUE`; serial prints `DUE dose=0`; buzzer and motor pulse. |
| 13–18 s | Click the red button once. | OLED shows `DOSE TAKEN`; serial prints `TAKEN dose=0`. |
| 18–28 s | On the next reminder, hold the button for 1.2 seconds. | OLED shows `SNOOZED`; serial prints `SNOOZE dose=1`; demo reminder returns after 10 seconds. |
| 18–23 s | Open the microSD component panel. | `/dose_log.csv` contains `DUE` and `TAKEN` rows. |
| 23–35 s | Let the next reminder expire without confirmation. | OLED shows `MISSED`; serial prints `MISSED dose=1`. |
| 35–45 s | Show BOM and wiring table. | Six peripherals, 23 wires, total parts cost $44.00. |

Narration: “MedBox is a complete offline medication loop. One large button confirms the dose, three feedback channels make the reminder noticeable, and every event is written to the local card. The same firmware runs in Velxio and on a $44 FireBeetle build.”

## Real-build evidence sequence

1. **Within 7 days of notification:** photograph every received part with the order/notification visible.
2. **Assembly:** photograph the breadboard from above with the pin labels readable.
3. **Week 4 progress:** photograph the powered board with `MedBox ready rtc=yes sd=yes` in the serial monitor.
4. **Final:** record a continuous take showing `DUE`, button confirmation, `TAKEN`, the OLED and the CSV log.
5. Publish the final photos, video and build guide only after the user approves public posting.
