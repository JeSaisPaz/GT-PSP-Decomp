// Edits the decompiled option script of the player's disc: our own lines, placed after anchor lines.
// Returns the methods it changed, which are the only ones taken from the rebuilt script.

import { BINDINGS, CONTROL_ROWS, ROWS } from './layout.mjs';
import { LANGUAGE, editor, say } from './edit.mjs';

const BODY = 'Pane::Tab::Body';
const PAGE = `${BODY}::Misc::ScrollClip::space`;
const widget = (path) => `__var("${path}", 0)`;
const menu = (page, name) => widget(`${page}::PC::${name}::OptionMenu`);
const row = (name) => menu(PAGE, name);
const CONTROLS = `${BODY}::Device::ScrollClip::space`;
const control = (name) => menu(CONTROLS, name);
// The natives runtime/mod/pc_natives.hpp adds to the game.
const pc = (name) => `__var("main::pdiext::MSystemPatch::${name}", 0)`;
const IN_MENU = '((((__var("main::GameSequence::getCurrentSequence", 0)()) as unknown) == ((__var("main::GameSequence::MENU", 0)) as unknown)) as unknown as boolean)';
const array = (items) => `([${items.join(', ')}] as unknown as AdhocVal)`;

const list = (...keys) => array(keys.map(say));
// A list from the runtime, its first entry in the game's language.
const native = (key, first) => ({
  declare: first && [`  pc_list = ${pc('pcList')}("${key}");`, `  pc_list[(("0") as unknown as string)] = ${say(first)};`],
  entries: first ? 'pc_list' : `${pc('pcList')}("${key}")`,
});

// Per layout.mjs row: [PC setting, its entries, the entry "Restore Default" picks]
const SETTINGS = {
  Mode: ['screen_mode', { entries: list('window', 'borderless', 'fullscreen') }, 0],
  Monitor: ['monitor', native('monitor'), 0],
  Resolution: ['resolution', native('resolution', 'sameScreen'), 0],
  Look: ['renderer', { entries: list('original', 'enhanced') }, 0],
  ClearAir: ['clear_air', { entries: list('off', 'on') }, 1],
  Anisotropy: ['anisotropy', native('anisotropy', 'off'), 0],
  FrameRate: ['fps', native('fps'), 0],
  SharpTextures: ['upscale_textures', { entries: list('off', 'sharpText', 'sharpAll') }, 0],
  AntiAliasing: ['antialiasing', { entries: array([say('off'), '"FXAA"', '"SMAA"']) }, 2],
  ColourGrade: ['colour_grade', { entries: list('off', 'on') }, 0],
  Bloom: ['bloom', { entries: list('off', 'on') }, 0],
  Vignette: ['vignette', { entries: list('off', 'on') }, 0],
  HdArt: ['hd_art', { entries: list('off', 'on') }, 1],
  TrackDetail: ['track_detail', { entries: list('full', 'lower') }, 0],
  CarLighting: ['car_lighting', { entries: list('original', 'modern') }, 0],
  HdTracks: ['hd_tracks', { entries: list('off', 'on') }, 1],
};
const STICK = { DeadZone: 'pad_deadzone', Sensitivity: 'steer_sensitivity', PedalFullAt: 'pedal_full_at' };
const RESTORE = `${PAGE}::Misc::Default::Button.onActivate`;

// The game's own default key map: what its "Restore Default" on the Controls page picks.
const DEFAULT_KEYS = {
  L: { L_button: 7, up_button: 3, left_button: 0, right_button: 0, down_button: 2, Lstick: 0 },
  R: { R_button: 5, triangle_button: 4, square_button: 2, circle_button: 1, cross_button: 0, select_button: 6, start_button: 0 },
};
// The game's own lists for the key map: hidden, but still what it reads and stores.
const keyList = (name) => widget(`${BODY}::Device::PlaceHolder${name in DEFAULT_KEYS.L ? 'L' : 'R'}::OptionMenu_${name}`);
const tellNative = (list_) => `${pc('pcSet')}(${list_}.key_info.name, ${list_}.key_info.key_action_list[((${list_}.index) as unknown as string)]);`;
const defaultKey = (name) => [
  `${keyList(name)}.setIndex(context, (${{ ...DEFAULT_KEYS.L, ...DEFAULT_KEYS.R }[name]} as int));`, tellNative(keyList(name))];

// What the game's own "Restore Default" does here: the online settings, which this page hides.
const RESTORE_BATTLE = [
  ['DelayRatio', 1], ['ShuffleBase', 500], ['ShuffleRatio', 10],
].map(([slider, value]) => `  (__attr(battle, "${slider}::slider")).index = (${value} as int);\n`
  + `  (__attr(battle, "${slider}::slider")).reflect(context);\n`).join('');

// Fills one list and picks `index`.
const fill = (list_, entries, index) => [
  `  ${list_}.initialize(context, OptionRoot, __var("hidden::Item", 0), ${entries}, (null as unknown as AdhocVal), true);`,
  `  ${list_}.setIndex(context, ${index});`,
];
const label = (path, text) => `  ${widget(path + '::TextFace')}.text = ${say(text)};`;

// The pad picture is hidden on the Controls page, so its focus handler is free to be the body of our
// watcher and its one attribute to hold it. A function of our own would crash the game when it runs.
const OUTLINE = `${BODY}::Device::Outline`;
const WATCHER_METHOD = `${OUTLINE}.onFocusLeave`;
const WATCHER = `${widget(OUTLINE)}.last_focus_widget_name`;

// Press-to-set, run every few frames: entry 1 of a row asks for a key; while no capture waits, each
// row shows what the button with its action is bound to. Nothing is remembered between two runs.
const WATCH = [
  ...LANGUAGE,
  '  let pc_text!: AdhocVal;',
  `  if (((((${pc('pcCaptureState')}()) as unknown) != (((1 as int)) as unknown)) as unknown as boolean)) {`,
  `    if (((((${control('Restore')}.index) as unknown) == (((1 as int)) as unknown)) as unknown as boolean)) {`,
  `      ${pc('pcSet')}("bindings", (2 as int));`,
  `      ${control('Restore')}.setIndex(context, (0 as int));`,
  ...Object.values(DEFAULT_KEYS).flatMap(Object.keys).flatMap(defaultKey).map((line) => `      ${line}`),
  '    }',
  ...BINDINGS.flatMap(([name, action, usual]) => [
    `    if (((((${control(name)}.index) as unknown) == (((1 as int)) as unknown)) as unknown as boolean)) {`,
    `      ${control(name)}.setIndex(context, (0 as int));`,
    // No button of a player's own key map does this: it gets its usual one.
    `      if (((!${pc('pcCapture')}("${action}")) as unknown as boolean)) {`,
    ...defaultKey(usual).map((line) => `        ${line}`),
    `        ${pc('pcCapture')}("${action}");`,
    '      }',
    // The list shows its entry's text again after setIndex, so the entry says it too.
    `      ${control(name)}.getItem((0 as int))[(("label") as unknown as string)].text = ${say('press')};`,
    `      ${control(name)}[(("label") as unknown as string)].text = ${say('press')};`,
    '    } else {',
    `      if (((((${control(name)}.index) as unknown) == (((2 as int)) as unknown)) as unknown as boolean)) {`,
    `        ${control(name)}.setIndex(context, (0 as int));`,
    '      }',
    `      pc_text = ${pc('pcText')}("${action}");`,
    `      if (((((${control(name)}[(("label") as unknown as string)].text) as unknown) != ((pc_text) as unknown)) as unknown as boolean)) {`,
    `        ${control(name)}.getItem((0 as int))[(("label") as unknown as string)].text = pc_text;`,
    `        ${control(name)}.getItem((0 as int))[(("labelf") as unknown as string)].text = pc_text;`,
    `        ${control(name)}[(("label") as unknown as string)].text = pc_text;`,
    '      }',
    // Makes it measure the text again: the list gets its own width only when the page is shown.
    `      ${control(name)}[(("label") as unknown as string)].scale_x = (1.0 as float);`,
    '    }',
  ]),
  '  }',
  '  return;',
];

export function patchScript(ts) {
  const { after, before, replace, body, result } = editor(ts);

  after('reflectMisc',
    '  (__attr(battle, "ShuffleRatio::slider")).setup(context, (1 as int), (null as unknown as AdhocVal), (null as unknown as AdhocVal), true, (10 as int));\n',
    ...LANGUAGE,
    '  let pc_list!: AdhocVal;',
    label(`${PAGE}::PC::Title`, 'display'),
    `  ${widget('Pane::Tab::Header::Misc::balloon')}.text = ${say('display')};`,
    ...ROWS.flatMap(([name, text]) => {
      const [key, { declare = [], entries }] = SETTINGS[name];
      return [label(`${PAGE}::PC::${name}`, text), ...(declare || []), ...fill(row(name), entries, `${pc('pcGet')}("${key}")`)];
    }));

  // The scroll bars of our two pages, connected as the game connects those of General and Sound.
  after('Pane.initialize', '  __var("Tab::Body::Sound::ScrollBar", 5).adjustment = adj2;\n',
    ...['Device', 'Misc'].flatMap((page) => [
      '  adj2 = __var("main::menu::MAdjustment", 1)();',
      `  __var("Tab::Body::${page}::ScrollClip", 0).v_adjustment = adj2;`,
      `  __var("Tab::Body::${page}::ScrollBar", 0).adjustment = adj2;`]));

  // The Controls page.
  replace('reflectDevice',
    '    reflectKeyConfig(context, option_menu);\n    __leave(0, 6);\n  }\n  __leave(0, 3);\n',
    '    reflectKeyConfig(context, option_menu);',
    `    ${tellNative('option_menu')}`,
    '    __leave(0, 6);', '  }', '  __leave(0, 3);',
    ...LANGUAGE,
    `  ${pc('pcSet')}("bindings", (0 as int));`,
    ...CONTROL_ROWS.map(([name, text]) => label(`${CONTROLS}::PC::${name}`, text)),
    ...BINDINGS.flatMap(([name, action]) =>
      fill(control(name), array([`${pc('pcText')}("${action}")`, say('set'), say('cancel')]), '(0 as int)')),
    ...Object.entries(STICK).flatMap(([name, key]) =>
      fill(control(name), `${pc('pcList')}("${key}")`, `${pc('pcGet')}("${key}")`)),
    ...fill(control('Mouse'), list('off', 'on'), `${pc('pcGet')}("mouse_menu")`),
    ...fill(control('Restore'), list('keep', 'restore'), '(0 as int)'),
    `  ${WATCHER} = __var("main::menu::MScriptWatcher", 0)(context, ${widget(OUTLINE)}.onFocusLeave);`,
    `  ${WATCHER}.interval = (6 as int);`,
    `  ${WATCHER}.append();`);
  body(WATCHER_METHOD, `"${OUTLINE}"]);`, '__rawMethodDefine("onFocusLeave", (self: AdhocVal, context: AdhocVal) => {\n', ...WATCH);
  after('OptionRoot.onFinalize', '  Pane.finalize(context);\n',
    // In a race the page opens again without being loaded anew: empties the lists it fills.
    ...[...ROWS.map(([name]) => row(name)), ...CONTROL_ROWS.map(([name]) => control(name))].map((list_) => `  ${list_}.finalize(context);`),
    `  ${WATCHER}.remove();`,
    `  ${WATCHER} = (null as unknown as AdhocVal);`);
  // Cancel: bindings are stored as they are set, so they are put back.
  replace('closeImpl', '    self.close(context);\n', `    ${pc('pcSet')}("bindings", (1 as int));`, '    self.close(context);');

  // OK only: Cancel also runs the apply methods.
  after('applyAll',
    '  self.is_closing = true;\n  option = game_option();\n',
    ...ROWS.map(([name]) => `  ${pc('pcSet')}("${SETTINGS[name][0]}", ${row(name)}.index);`),
    ...[...Object.entries(STICK), ['Mouse', 'mouse_menu']].map(([name, key]) => `  ${pc('pcSet')}("${key}", ${control(name)}.index);`));
  replace(RESTORE, RESTORE_BATTLE,
    ...ROWS.map(([name]) => `  ${row(name)}.setIndex(context, (${SETTINGS[name][2]} as int));`));

  // User music from the memory stick is not there to choose.
  replace('reflectSound', '  user_bgm.visible = user_bgm_unlocked;\n', '  user_bgm.visible = false;');

  // In a race: the page lies over the paused race (race.mjs), whose music and page stay.
  replace('OptionRoot.open', '  context.startPage(OptionRoot);\n',
    `  if (${IN_MENU}) {`, '    context.startPage(OptionRoot);', '  } else {', '    context.pushPage(OptionRoot);', '  }');
  before('OptionRoot.close', '  __var("main::SequenceUtil::startProject", 0)(context, __var("main::GameSequence::getArgument", 1)());\n',
    `  if (!${IN_MENU}) {`,
    '    context.closePage(OptionRoot);',
    '    __var("main::ORG", 0).pauseHandleAvailable = true;',
    '    return;',
    '  }');
  replace('OptionRoot.onFinalize', '  self.config_psp = (null as unknown as AdhocVal);\n  __var("SoundUtil::BGMFadeout", 1)((1.0 as float));\n',
    '  self.config_psp = (null as unknown as AdhocVal);',
    `  if (${IN_MENU}) {`, '    __var("SoundUtil::BGMFadeout", 1)((1.0 as float));', '  }');

  return result();
}
