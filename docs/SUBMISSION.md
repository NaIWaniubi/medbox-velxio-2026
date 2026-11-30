# Submission notes

## One-line summary

MedBox is a $44 offline medication reminder that confirms doses with one large button and stores every reminder, confirmation and missed dose on a local microSD card.

## Short story

Medication reminders often fail at the exact moment connectivity or smartphone access is least reliable. MedBox moves the entire reminder loop onto a FireBeetle ESP32-C6: a DS3231 triggers the schedule, the OLED names the state, an active buzzer and vibration motor announce it, a large button confirms it, and the microSD card preserves the audit trail. The demo mode compresses an eight-hour-style workflow into under a minute without changing the state machine.

The project deliberately avoids an unsupported voice module in the simulator. Every submitted feature is backed by a wired peripheral, firmware path and visible state.

## Judging criteria

| Criterion | Evidence |
|---|---|
| It works | Real Velxio compilation and runtime; serial output proves `DUE → TAKEN` and `DUE → MISSED`. |
| It can be built | Eligible DFRobot parts only; $44.00 BOM; complete 23-wire table; stock Arduino FQBN. |
| Idea quality | Offline, one-button medication confirmation with local audit history and multi-channel feedback. |
| Clarity | Importable `.vlx`, readable firmware, deterministic demo, 45-second script and reproducible generator. |

## Verification record

- `node --test test/medbox.test.mjs`: **9/9 pass**.
- Velxio compile: **successful**, ESP32-C6 image generated.
- Velxio runtime: `MedBox ready rtc=yes sd=yes`, `DUE dose=0`, `TAKEN dose=0`.
- Missed path: `DUE` followed by `MISSED` after the confirmation timeout.
- Binary size: approximately 320 KB in a 3 MB application partition.

## Submission package

- `medbox.vlx` — public simulator project.
- `README.md` — overview and run instructions.
- `docs/BOM.csv` — eligible parts and total.
- `docs/WIRING.md` — exact connections.
- `docs/DEMO-SCRIPT.md` — demo and real-build evidence plan.
- `docs/velxio-*.png` — simulator evidence.
- `firmware/medbox.ino` — complete source.

## Public submission

- **Velxio project:** <https://velxio.dev/project/74a66a21-cb71-494c-b28b-e9117be0c83c>
- **Public source:** <https://github.com/NaIWaniubi/medbox-velxio-2026>
- **Hackathon result:** Velxio confirms “MedBox — Offline Medication Reminder is entered. Good luck!”
- **Parts check:** $44.00 of the $100 DFRobot prize; all seven modules accepted.
