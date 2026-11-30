# MedBox — offline medication reminder

A deterministic medication-reminder prototype built for the Velxio DFRobot challenge. A large physical button confirms each dose; the OLED shows the state, an active buzzer and vibration motor announce it, the DS3231 keeps time, and the microSD card stores an audit log. No network, account or cloud service is involved.

**Public Velxio project:** <https://velxio.dev/project/74a66a21-cb71-494c-b28b-e9117be0c83c>

**Public source:** <https://github.com/NaIWaniubi/medbox-velxio-2026>

## Why MedBox

Most reminder apps assume connectivity and a smartphone. MedBox moves the complete loop onto one low-cost microcontroller: **remind → confirm → record → show the next dose**. The interaction is deliberately one large button so it can be operated with low vision, tremor or limited digital literacy.

The Velxio project contains six peripherals, 23 wires and the complete Arduino firmware. The state machine has five explicit states: `IDLE`, `DUE`, `SNOOZED`, `CONFIRMED`, `MISSED`. A short press confirms the dose; holding the button for 1.2 seconds snoozes it for five minutes (10 seconds in demo mode).

## Build and run

### Velxio simulator

1. Open <https://velxio.dev/editor>.
2. Import `medbox.vlx`.
3. Wait for the three Arduino libraries to install.
4. Click **Compile**, then **Run**.
5. After 8 seconds the reminder enters `DUE`.
6. Click and hold the red push button for about 200 ms.
7. The OLED shows `DOSE TAKEN` and the serial monitor prints `TAKEN dose=0`.
8. On the next reminder, hold the button for 1.2 seconds to see `SNOOZED`; a short press after it returns confirms the dose.
9. After 5 seconds the device returns to idle; the next demo reminder is 30 seconds later.

The demo mode is intentionally compressed. Set `DEMO_MODE` to `false` for the 08:00, 12:00 and 18:00 schedule.

### Real hardware

Use the board and pin map in [`docs/WIRING.md`](docs/WIRING.md), install the Arduino ESP32 board package, and select:

```text
esp32:esp32:dfrobot_firebeetle2_esp32c6
```

Install **Adafruit SSD1306**, **Adafruit GFX Library**, **Adafruit BusIO** and the ESP32 **SD** library. Upload `firmware/medbox.ino` at 115200 baud.

## Dose log

The device creates `/dose_log.csv` with a header and appends one row per event:

```csv
millis,time,event,dose_index
12345,08:00:02,DUE,0
15678,08:00:12,TAKEN,0
```

Events are `DUE`, `SNOOZE`, `TAKEN` and `MISSED`. A 1.2-second hold snoozes the dose; if no reminder is confirmed within 30 seconds, the device records `MISSED`; the event stays on the card for later review.

## Local verification

```bash
node scripts/generate-vlx.mjs
node --test test/*.test.mjs
```

The nine checks validate the project envelope, embedded firmware, all six components, all 23 wires, physical GPIO availability, pin consistency, interrupt-driven confirmation, long-press snooze and schedule deduplication.

## Parts and documentation

- [`docs/BOM.csv`](docs/BOM.csv) — eligible parts, total **$44.00**.
- [`docs/WIRING.md`](docs/WIRING.md) — complete connection table.
- [`docs/DEMO-SCRIPT.md`](docs/DEMO-SCRIPT.md) — short demo and real-build photo sequence.
- [`docs/SUBMISSION.md`](docs/SUBMISSION.md) — judging-criteria evidence and submission notes.

## Project files

```text
medbox.vlx                 importable Velxio project
firmware/medbox.ino        complete firmware
scripts/generate-vlx.mjs   reproducible project generator
test/medbox.test.mjs       project and pin-map tests
docs/                      BOM, wiring, demo and submission evidence
```

## License

Original MedBox firmware, project files and documentation are MIT licensed. Arduino libraries and Velxio retain their own licenses.
