// Changes the player's option.mproject: the "Other" page becomes our "Display" page, the "Controls"
// page gets one row per action, and the rows with no meaning on a PC are hidden. This file holds
// only anchor names and our own texts: every row is a copy of one of the player's own "Display"
// rows, filled by script.mjs.

import { TEXTS } from './texts.mjs';

// [row, text, column, line]
export const ROWS = [
  ['Mode', 'screenMode', 0, 0],
  ['Monitor', 'monitor', 1, 0],
  ['Resolution', 'resolution', 0, 1],
  ['Look', 'look', 1, 1],
  ['ClearAir', 'clearAir', 0, 2],
  ['Anisotropy', 'filter', 1, 2],
  ['FrameRate', 'fps', 0, 3],
  ['SharpTextures', 'sharp', 1, 3],
  ['AntiAliasing', 'antialiasing', 0, 4],
  ['ColourGrade', 'colour', 1, 4],
  ['Bloom', 'bloom', 0, 5],
  ['Vignette', 'vignette', 1, 5],
  ['HdArt', 'hdArt', 0, 6],
  ['TrackDetail', 'trackDetail', 1, 6],
  ['CarLighting', 'carLighting', 0, 7],
  ['HdTracks', 'hdTracks', 1, 7],
];
// Longer than the page's 185 pixels: its ScrollClip scrolls with the cursor.
const TOP = 20, LINE = 36, LINES = 1 + Math.max(...ROWS.map((r) => r[3]));

// The Controls page: [row, text and name of the action in runtime/mod/pc_natives.cpp, the list of the PSP
// button that has it in the game's default key map].
export const BINDINGS = [
  ['Accelerate', 'accelerate', 'cross_button'],
  ['Brake', 'brake', 'square_button'],
  ['Handbrake', 'handbrake', 'R_button'],
  ['SteerLeft', 'steerLeft', 'left_button'],
  ['SteerRight', 'steerRight', 'right_button'],
  ['Reverse', 'reverse', 'triangle_button'],
  ['GearUp', 'gearUp', 'down_button'],
  ['GearDown', 'gearDown', 'up_button'],
  ['View', 'view', 'select_button'],
  ['RearView', 'rearView', 'L_button'],
  ['Pause', 'pause', 'start_button'],
];
export const CONTROL_ROWS = [...BINDINGS.map(([name, text]) => [name, text]),
  ['DeadZone', 'deadZone'], ['Sensitivity', 'sensitivity'], ['PedalFullAt', 'pedalFullAt'],
  ['Mouse', 'mouseMenu'], ['Restore', 'restore']];
// The grid of the Sound page's volume rows.
const COLUMNS = [18, 164, 311], WIDTH = 139, LINE3 = 43;

function find(lines, text, from = 0, to = lines.length) {
  for (let i = from; i < to; i++) if (lines[i].trim() === text) return i;
  throw new Error('anchor missing: ' + (/\{"(.*)"\}/.exec(text)?.[1] ?? text));
}

// Index after the closing brace of the block opening on line `start`.
function blockEnd(lines, start) {
  let depth = 0;
  for (let i = start; i < lines.length; i++) {
    for (const c of lines[i]) depth += c === '{' ? 1 : c === '}' ? -1 : 0;
    if (depth === 0) return i + 1;
  }
  throw new Error('anchor missing: end of ' + lines[start]);
}

// The widget block named `name` within [from, to): [its first line, the line after it].
function widget(lines, name, from = 0, to = lines.length) {
  const start = find(lines, `name string{"${name}"}`, from, to) - 1;
  return [start, blockEnd(lines, start)];
}

// Replaces the first line equal to `from` within [start, end).
function replace(lines, from, to, start = 0, end = lines.length) {
  lines[find(lines, from, start, end)] = to;
}

const geometry = (r) => `geometry rectangle{${r}}`;
const setGeometry = (block, r) => { block[block.findIndex((l) => l.startsWith('geometry '))] = geometry(r); };

function setChildren(lines, index, delta) {
  const m = /^children\[(\d+)\]\{$/.exec(lines[index]);
  if (!m) throw new Error('anchor missing: children of line ' + index);
  lines[index] = `children[${Number(m[1]) + delta}]{`;
}

// The children list of the widget block starting at `start`.
function childrenOf(lines, start, end) {
  for (let i = start; i < end; i++) if (lines[i].startsWith('children[')) return i;
  throw new Error('anchor missing: children of line ' + start);
}

const hide = (lines, name, from, to) => lines.splice(widget(lines, name, from, to)[0] + 2, 0, 'visible digit{0}');

// A copy of one of the player's own "Display" rows, and the head of that section, under our names.
function templates(lines) {
  const [from, to] = widget(lines, 'Display');
  const display = lines.slice(from, to);

  // The script fills the lists, so the copied entries go.
  for (let at = 0, i = 0; i < 2; i++) {
    const vbox = find(display, "'Pulldown::OptionMenu::popup::vbox'{", at);
    const items = find(display, 'children[2]{', vbox);
    display.splice(items, blockEnd(display, items) - items);
    at = items;
  }
  const columns = [['Mode', 'DISPLAY_MODE', 18], ['ButtonDisplay', 'BUTTON_DISPLAY', 238]];
  const row = (name, text, column, rectangle) => {
    const [template, key] = columns[column % 2];
    const made = display.slice(...widget(display, template));
    replace(made, `name string{"${template}"}`, `name string{"${name}"}`);
    replace(made, `key string{"${key}"}`, `text string{"${TEXTS[text][0]}"}`);
    setGeometry(made, rectangle(columns[column % 2][2]));
    return made;
  };
  const [first] = widget(display, 'Mode');
  const [, last] = widget(display, 'ButtonDisplay');
  // The section: its head with the title line, our rows, its closing lines.
  const section = (rows, rectangle) => {
    const head = display.slice(0, first);
    replace(head, 'name string{"Display"}', 'name string{"PC"}');
    replace(head, 'key string{"DISPLAY"}', `text string{"${TEXTS.display[0]}"}`);
    setGeometry(head, rectangle);
    setChildren(head, childrenOf(head, 0, head.length), rows.length - 2);
    return [...head, ...rows.flat(), ...display.slice(last)];
  };
  return { row, section };
}

// Copies of the Sound page's ScrollClip, holding `content` alone, and of its scroll bar.
function scroller(lines, content, spaceRectangle) {
  const [sound, soundEnd] = widget(lines, 'Sound', widget(lines, 'Body')[0]);
  const clip = lines.slice(...widget(lines, 'ScrollClip', sound, soundEnd));
  const [space, spaceEnd] = widget(clip, 'space');
  clip[find(clip, clip.slice(space).find((l) => l.startsWith('geometry ')), space)] = geometry(spaceRectangle);
  const children = childrenOf(clip, space, spaceEnd);
  clip[children] = 'children[1]{';
  clip.splice(children + 1, blockEnd(clip, children) - children - 2, ...content);
  return { clip, bar: lines.slice(...widget(lines, 'ScrollBar', sound, soundEnd)) };
}

export function patchLayout(text) {
  const eol = text.includes('\r\n') ? '\r\n' : '\n';
  const lines = text.split(eol);
  const { row, section } = templates(lines);
  const pc = section(ROWS.map(([name, label, column, line]) =>
    row(name, label, column, (x) => `${x} ${TOP + line * LINE} 212 36`)), `0 2 468 ${TOP + LINES * LINE}`);
  const controlLines = Math.ceil(CONTROL_ROWS.length / COLUMNS.length);
  const controls = section(CONTROL_ROWS.map(([name, label], i) =>
    row(name, label, 0, () => `${COLUMNS[i % COLUMNS.length]} ${TOP + Math.floor(i / COLUMNS.length) * LINE3} ${WIDTH} 36`)),
    `0 2 468 ${TOP + controlLines * LINE3}`);

  // Rows with no meaning on a PC: the PSP's screen, speaker and memory stick music.
  const [display, displayEnd] = widget(lines, 'Display');
  hide(lines, 'Mode', display, displayEnd);
  hide(lines, 'SpeakerEQ');

  // The Controls page: our rows take the place of the pad picture and its lists.
  const [body] = widget(lines, 'Body');
  let [device, deviceEnd] = widget(lines, 'Device', body);
  // The page's title scrolls with them, as on the Sound page.
  replace(controls, `text string{"${TEXTS.display[0]}"}`, lines[find(lines, 'key string{"KEYCONFIG"}', device, deviceEnd)]);
  const { clip, bar } = scroller(lines, controls, `0 0 468 ${2 + TOP + controlLines * LINE3}`);
  for (const name of ['Title', 'PlaceHolderL', 'Outline', 'PlaceHolderR']) hide(lines, name, device, deviceEnd++);
  const children = childrenOf(lines, device, deviceEnd);
  setChildren(lines, children, 2);
  lines.splice(blockEnd(lines, children) - 1, 0, ...clip, ...bar);

  replace(lines, 'key string{"TITLE_MISC"}', `text string{"${TEXTS.display[0]}"}`);

  // The rest of the "Other" page: online settings wait, install and export have no PC meaning. Only
  // the "Restore Default" button stays.
  const [battle, battleEnd] = widget(lines, 'Battle');
  let [misc, miscEnd] = widget(lines, 'Misc', battleEnd);
  for (const name of ['Title', 'DataInstall', 'ExportData', 'Title0']) hide(lines, name, misc, miscEnd++);
  replace(lines, geometry('0 68 468 98'), geometry(`0 ${TOP + LINES * LINE + 2} 468 18`), misc, miscEnd);
  replace(lines, geometry('238 68 212 18'), geometry('238 0 212 18'), misc, miscEnd);
  hide(lines, 'Battle', battle, battleEnd);

  // Our section goes first in that page's list.
  let space = battle;
  while (space >= 0 && lines[space] !== 'name string{"space"}') space--;
  if (space < 0) throw new Error('anchor missing: space');
  const list = childrenOf(lines, space, battle);
  setChildren(lines, list, 1);
  lines.splice(list + 1, 0, ...pc);
  return lines.join(eol);
}
