// Edits the decompiled race script of the player's disc: Options in the pause menu. It opens over the
// paused race and closing it returns to the pause menu (script.mjs, "In a race").

import { LANGUAGE, editor, say } from './edit.mjs';

// Whether Options fits into the memory a race leaves: the PSP's own 32 MB are full.
const ROOM = '((((__var("main::pdiext::MSystemPatch::pcGet", 0)("spare_memory")) as unknown) == (((1 as int)) as unknown)) as unknown as boolean)';
const LIST = '__var("main::RaceMenuUtil::sAppendedSBox", 0).SBox1.ListBox';

export function patchRace(ts) {
  const { after, before, replace, result } = editor(ts);
  // Before the last icon, which leaves the race. The game has no text for ours, so it gets one here.
  before('createPauseMenu', '  icons.push(__var("RaceMenuUtil::Icon", 0)("EXIT", "icon_Q_exit.png", onExit));\n',
    ...LANGUAGE,
    '  let pc_icon!: AdhocVal;',
    '  let pc_image!: AdhocVal;',
    '  pc_icon = __var("RaceMenuUtil::Icon", 0)("OPTIONS", "icon_Q_change.png", onDriverChange);',
    '  icons.push(pc_icon);');
  before('createPauseMenu', '  __var("RaceMenuUtil::setClosed", 11)();\n',
    `  pc_icon.caption = ${say('options')};`,
    // The picture of the Options screen's first tab; the race has none that fits.
    `  if (${ROOM}) {`,
    '    context.getUpdateContext().loadGpb(__str(__var("main::PROJECT_ROOT_DIR", 0), "/option"), "OptionRoot");',
    `    pc_image = ${LIST}.getItemWidget(((icons.size) as unknown as number) - (((2 as int)) as unknown as number), context).image;`,
    '    pc_image.image_path = "image/gt5m/icon/opt_general.png";',
    '    pc_image.doInitialize(context);',
    '  }');
  after('removePauseMenu', '  __var("RaceMenuUtil::remove", 0)(context);\n',
    `  if (${ROOM}) {`,
    '    context.getUpdateContext().unloadGpb(__str(__var("main::PROJECT_ROOT_DIR", 0), "/option"), "OptionRoot");',
    '  }');
  // A function of our own would crash the game, so the driver change icon's serves both icons.
  replace('onDriverChange',
    '  __var("SoundUtil::BGMPause", 1)(true);\n  __var("main::sound", 2).play("ok");\n  slot_id = getPlayerSlot();\n',
    ...LANGUAGE,
    '  let pc_project!: AdhocVal;',
    `  if (((((${LIST}.getItemWidget(${LIST}.focus_index, context).icon.caption_key) as unknown) == (("OPTIONS") as unknown)) as unknown as boolean)) {`,
    `    if (!${ROOM}) {`,
    '      __var("main::sound", 2).play("cancel");',
    `      __var("DialogUtil::openConfirmDialog", 0)(context, __var("DialogUtil::OK", 0), ${say('noRoom')});`,
    '      return (2 as int);',
    '    }',
    '    __var("main::sound", 2).play("ok");',
    // Start would end the pause under the page.
    '    __var("main::ORG", 4).pauseHandleAvailable = false;',
    // Stays loaded for the next visit; the race itself unloads it when it ends.
    '    pc_project = gSequenceCondition.additional_projects.find("option");',
    '    if (((((pc_project) as unknown) == (((null as unknown as AdhocVal)) as unknown)) as unknown as boolean)) {',
    '      pc_project = __var("main::manager", 0).loadProject(__str("/", __var("main::PROJECT_ROOT_DIR", 0), "/option/option"));',
    '      gSequenceCondition.additional_projects[(("option") as unknown as string)] = pc_project;',
    '      __var("OptionProject::onLoad", 0)(context.getUpdateContext());',
    // That sets the page transitions of Options: the race's back.
    '      __var("SequenceUtil::setPageTransition", 0)(({ "*,LoadingRoot": __var("CursorProject::GTLogoTransition", 0), "*,*": __var("CursorProject::ColorTransition", 0) } as unknown as AdhocVal));',
    '    } else {',
    '      __var("OptionProject::OptionRoot", 0).open(context);',
    '    }',
    '    return (2 as int);',
    '  }',
    '  __var("SoundUtil::BGMPause", 1)(true);',
    '  __var("main::sound", 2).play("ok");',
    '  slot_id = getPlayerSlot();');
  return result();
}
