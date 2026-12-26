// Edits the decompiled scripts of the main menu (projects/gt5m/arcade) and of the opening movie
// (projects/gt5m/play_movie) of the player's disc.

import { LANGUAGE, editor, say } from './edit.mjs';

export function patchMenu(ts) {
  const { replace, result } = editor(ts);
  // Ad hoc: the game's own "cannot be selected in this version" case, always, with our text.
  const head = `  let txt!: AdhocVal;
  if (((((gGameStatus.config.limited_mode) as unknown as number) & ((__var("IconBox::DISABLE_FLAG::adhoc", 1)) as unknown as number)) as unknown as boolean)) {
    __var("main::sound", 2).play("cancel");
    BalloonTip.reset_value();
`;
  replace('on_adhoc_check', `${head}    txt = context.translate(GTTopRoot, "Arcade", "cannot_select_in_this_version");\n`,
    '  let txt!: AdhocVal;',
    ...LANGUAGE,
    '  if (true) {',
    '    __var("main::sound", 2).play("cancel");',
    '    BalloonTip.reset_value();',
    `    txt = ${say('later')};`);
  return result();
}

// The movie page has no pointer: the mouse is told that a click ends it.
export function patchMovie(ts) {
  const { after, before, result } = editor(ts);
  const plays = (on) => `  __var("main::pdiext::MSystemPatch::pcSet", 0)("movie", (${on} as int));`;
  after('MovieRoot.onInitialize', '  MovieFace.play_movie(context);\n', plays(1));
  before('MovieRoot.onFinalize', '  MovieFace.stop_movie(context);\n', plays(0));
  return result();
}
