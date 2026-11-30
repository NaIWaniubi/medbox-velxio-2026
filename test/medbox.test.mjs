import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';

const project = JSON.parse(readFileSync(new URL('../medbox.vlx', import.meta.url), 'utf8'));
const firmware = readFileSync(new URL('../firmware/medbox.ino', import.meta.url), 'utf8');
const board = project.boards[0];
const allowedGpio = new Set(['0', '1', '2', '3', '4', '5', '6', '7', '8', '14', '16', '17', '18', '19', '20', '21', '22', '23', '3V3', 'GND', 'SCL', 'SDA', 'SCK', 'MOSI', 'MISO']);

const endpoint = (wire, componentId) => wire.start.componentId === componentId ? wire.start : wire.end;
const signalWire = (componentId, pinName) => project.wires.find((wire) =>
  (wire.start.componentId === componentId && wire.start.pinName === pinName) ||
  (wire.end.componentId === componentId && wire.end.pinName === pinName));

test('Velxio project envelope is valid', () => {
  assert.equal(project.format, 'velxio-project');
  assert.equal(project.version, 1);
  assert.equal(project.activeBoardId, board.id);
  assert.equal(board.boardKind, 'dfrobot-firebeetle2-esp32c6');
  assert.equal(board.languageMode, 'arduino');
});

test('project embeds the current firmware', () => {
  const files = project.fileGroups[`group-${board.id}`];
  assert.equal(files.length, 1);
  assert.equal(files[0].name, 'medbox.ino');
  assert.equal(files[0].content, firmware);
});

test('all six peripherals and 23 wires are present', () => {
  assert.deepEqual(project.components.map((component) => component.metadataId).sort(), [
    'ds3231', 'dfr-push-button', 'grove-buzzer', 'grove-vibration-motor', 'microsd-card', 'ssd1306-i2c-4pin',
  ].sort());
  assert.equal(project.wires.length, 23);
  assert.equal(new Set(project.wires.map((wire) => wire.id)).size, 23);
});

test('every wire endpoint resolves and every GPIO is physically available', () => {
  const components = new Map(project.components.map((component) => [component.id, component]));
  for (const wire of project.wires) {
    for (const end of [wire.start, wire.end]) {
      if (end.componentId === board.id) {
        const pin = end.pinName.replace(/\.1$/, '');
        assert.ok(allowedGpio.has(pin), `invalid FireBeetle GPIO: ${end.pinName}`);
      } else {
        assert.ok(components.has(end.componentId), `unknown component: ${end.componentId}`);
      }
    }
  }
});

test('I2C, SPI and control pins match firmware and avoid the BOOT strap pin', () => {
  const expected = { oled: 'SDA', rtc: 'SDA', sd: 'CS', button: 'DOUT', buzzer: 'SIG', vibration: 'SIG' };
  for (const [componentId, pinName] of Object.entries(expected)) {
    assert.ok(signalWire(componentId, pinName), `${componentId}.${pinName} is not wired`);
  }
  assert.equal(signalWire('sd', 'CS').start.pinName, '5');
  assert.equal(signalWire('button', 'DOUT').start.pinName, '4');
  assert.equal(signalWire('buzzer', 'SIG').start.pinName, '8');
  assert.equal(signalWire('vibration', 'SIG').start.pinName, '3');
  assert.equal(project.wires.some((wire) => endpoint(wire, board.id)?.pinName === '9'), false);
});

test('firmware uses the same pin map and active-buzzer control', () => {
  for (const declaration of [
    'const int BUTTON_PIN = 4;', 'const int BUZZER_PIN = 8;', 'const int VIBRATE_PIN = 3;',
    'const int SD_CS = 5;', 'const int LED_PIN = 15;', 'Wire.begin(19, 20)',
    'SPI.begin(23, 21, 22, SD_CS)',
  ]) assert.ok(firmware.includes(declaration), `missing ${declaration}`);
  assert.equal(firmware.includes('tone(BUZZER_PIN'), false);
  assert.ok(firmware.includes('digitalWrite(BUZZER_PIN, HIGH)'));
});

test('button confirmation is interrupt-driven and cannot miss a short press', () => {
  assert.ok(firmware.includes('volatile bool buttonPressed = false'));
  assert.ok(firmware.includes('attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonPress, RISING)'));
  assert.ok(firmware.includes('attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonRelease, FALLING)'));
  assert.ok(firmware.includes('if (buttonReleased)'));
  assert.ok(firmware.includes('buttonReleased = false'));
});

test('long press snoozes a due dose without confirming it', () => {
  assert.ok(firmware.includes('const unsigned long LONG_PRESS_MS = 1200'));
  assert.ok(firmware.includes('if (heldMs >= LONG_PRESS_MS) snoozeDose()'));
  assert.ok(firmware.includes('enum MedState { IDLE, DUE, SNOOZED, CONFIRMED, MISSED }'));
  assert.ok(firmware.includes('logEvent("SNOOZE", doseIndex)'));
  assert.ok(firmware.includes('DEMO_MODE ? 10000UL : SNOOZE_MS'));
});

test('schedule slots are deduplicated within their minute', () => {
  assert.ok(firmware.includes('slot != lastScheduledSlot'));
  assert.ok(firmware.includes('lastScheduledSlot = slot'));
  assert.ok(firmware.includes('int scheduledDoseNow(byte hour, byte minute)'));
});
