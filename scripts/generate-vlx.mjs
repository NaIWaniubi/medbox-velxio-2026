import { readFileSync, writeFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const firmware = readFileSync(resolve(root, 'firmware/medbox.ino'), 'utf8');
const board = 'dfrobot-firebeetle2-esp32c6';
const components = [
  { id: 'oled', metadataId: 'ssd1306-i2c-4pin', x: 690, y: 80, properties: { i2cAddress: '0x3c' } },
  { id: 'rtc', metadataId: 'ds3231', x: 690, y: 300, properties: { temperature: 25 } },
  { id: 'sd', metadataId: 'microsd-card', x: 920, y: 90, properties: {} },
  { id: 'button', metadataId: 'dfr-push-button', x: 920, y: 320, properties: {} },
  { id: 'buzzer', metadataId: 'grove-buzzer', x: 1160, y: 80, properties: {} },
  { id: 'vibration', metadataId: 'grove-vibration-motor', x: 1160, y: 320, properties: {} },
];

let wireNo = 0;
const wire = (boardPin, componentId, pinName, color) => ({
  id: `w-${String(++wireNo).padStart(2, '0')}`,
  start: { componentId: board, pinName: boardPin },
  end: { componentId, pinName },
  color,
});

const wires = [
  wire('3V3', 'oled', 'VCC', '#ff3b30'), wire('GND', 'oled', 'GND', '#111111'),
  wire('SCL', 'oled', 'SCL', '#ffd23a'), wire('SDA', 'oled', 'SDA', '#3aa3ff'),
  wire('3V3.1', 'rtc', 'VCC', '#ff3b30'), wire('GND.1', 'rtc', 'GND', '#111111'),
  wire('SCL.1', 'rtc', 'SCL', '#ffd23a'), wire('SDA.1', 'rtc', 'SDA', '#3aa3ff'),
  wire('3V3', 'sd', 'VCC', '#ff3b30'), wire('GND', 'sd', 'GND', '#111111'),
  wire('SCK', 'sd', 'SCK', '#ffd23a'), wire('MOSI', 'sd', 'DI', '#3aa3ff'),
  wire('MISO', 'sd', 'DO', '#22c55e'), wire('5', 'sd', 'CS', '#a855f7'),
  wire('3V3.1', 'button', 'VCC', '#ff3b30'), wire('GND.1', 'button', 'GND', '#111111'),
  wire('4', 'button', 'DOUT', '#3aa3ff'),
  wire('3V3', 'buzzer', 'VCC', '#ff3b30'), wire('GND', 'buzzer', 'GND', '#111111'),
  wire('8', 'buzzer', 'SIG', '#3aa3ff'),
  wire('3V3.1', 'vibration', 'VCC', '#ff3b30'), wire('GND.1', 'vibration', 'GND', '#111111'),
  wire('3', 'vibration', 'SIG', '#3aa3ff'),
];

const project = {
  format: 'velxio-project',
  version: 1,
  exportedAt: new Date().toISOString(),
  name: 'MedBox — offline medication reminder',
  boards: [{
    id: board,
    boardKind: board,
    x: 80,
    y: 70,
    name: 'MedBox Controller',
    languageMode: 'arduino',
    serialBaudRate: 115200,
    libraries: ['Adafruit SSD1306', 'Adafruit GFX Library', 'SD'],
  }],
  fileGroups: { [`group-${board}`]: [{ name: 'medbox.ino', content: firmware }] },
  folderGroups: {},
  components,
  wires,
  activeBoardId: board,
};

writeFileSync(resolve(root, 'medbox.vlx'), JSON.stringify(project, null, 2));
console.log(`Generated medbox.vlx: ${components.length} components, ${wires.length} wires`);
