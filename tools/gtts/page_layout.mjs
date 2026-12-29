// The layout of the page a mod opens (gtts:ui openPage, ask) as a menu project of the game: projects/gt5m/gtmod. The
// lines are copies of the pieces in `hidden`; runtime/mod/gtts/pages.ts fills them and page.ts holds their handlers.
// The pieces look like those of the game's garage and options pages; the pictures come from the player's own disc.

const rgba = (c) => `RGBA{${c.join(' ')}}`;
const property = (name, v) => {
  if (name === 'colour') return `color[${v.length}]{\n${v.map(rgba).join('\n')}\n}`;
  if (name === 'at') return `geometry rectangle{${v.join(' ')}}`;
  if (Array.isArray(v)) return `${name} ${rgba(v)}`;
  return typeof v === 'number' ? `${name} digit{${v}}` : `${name} string{"${v}"}`;
};
const w = (type, name, properties = {}, children = []) => [`${type}{`, `name string{"${name}"}`,
  ...Object.entries(properties).map(([k, v]) => property(k, v)),
  ...(children.length ? [`children[${children.length}]{`, ...children, '}'] : []), '}'].join('\n');

const P = 'image/component/psp/', G = 'image/gt5m/';
const BLUE = [[148, 205, 235, 255], [148, 205, 235, 255], [61, 165, 217, 255], [61, 165, 217, 255]];
const LIGHT = [[26, 26, 26, 255]], DARK = [[12, 12, 12, 255]], INK = [180, 210, 225, 255], GREY = [96, 96, 96, 255], BLACK = [0, 0, 0, 255];
const NONE = [[0, 0, 0, 0]];
const CHOSEN = [[255, 164, 52, 255], [255, 164, 52, 255], [194, 92, 5, 255], [194, 92, 5, 255]], WHITE = [255, 255, 255, 255];
const BAND = [[43, 47, 56, 245], [43, 47, 56, 245], [11, 12, 16, 245], [11, 12, 16, 245]], EDGE = [139, 147, 163, 170];
// When a piece is seen: chosen, open, or not to be chosen.
const lit = { visible_condition: 2, visible_compare: 2 }, dull = { visible_condition: 8, visible_compare: 8 };
const LEFT = 3, CENTRE = 4, RIGHT = 5;

const text = (name, at, p = {}) => w('TextFace', name, { at, text_color: INK, font: 'default', align: LEFT, adjust_scale: 1, ...p });
const fill = (name, colour, p = {}) => w('ColorFace', name, { ...p, opacity: 0.9, colour });
const image = (name, at, path, p = {}) => w('ImageFace', name, { at, ...p, ...(path ? { image_path: path } : {}) });
const field = (name, right, p) => w('FrameImageFace', name, { ...p, image_path: P + 'pulldown_base.png', r_image_path: P + right, frame_width: 18, frame_height: 18 });
const shadow = (at) => w('FrameImageFace', 'shadow', { at, opacity: 0.5, tl_image_path: P + 'pulldown_flame.png', frame_width: 5, frame_height: 5 });

// A line that is pressed: a button, a toggle, a field to write in, a row of a table.
const cells = [0, 1, 2, 3, 4, 5, 6, 7].map((i) => text('c' + i, [0, 0, 40, 22], { visible: 0 }));
const line = (name, p, more = []) => w('Composite', name, { has_script: 1, at: [0, 0, 440, 24], ...p }, [
  fill('bg', LIGHT), fill('bgf', BLUE, lit), ...more]);
const row = line('Row', { can_focus: 1, cursor_align_y: 0.75 }, [
  image('icon', [6, 2, 20, 20], '', { visible: 0 }), text('label', [12, 0, 280, 24]), text('value', [220, 0, 208, 24], { align: RIGHT })]);
const cellRow = line('Cells', { can_focus: 1, cursor_align_y: 0.75 }, [fill('mark', [[61, 165, 217, 255]], { at: [0, 0, 3, 22] }), ...cells]);
// A line that holds a field of its own, a choice or a slider; or one that only tells something.
const holder = line('Holder', {}, [text('label', [12, 0, 200, 24]),
  w('ColorFace', 'track', { at: [220, 9, 208, 6], colour: DARK, visible: 0 }), w('ColorFace', 'bar', { at: [220, 9, 8, 6], colour: BLUE, visible: 0 })]);

const option = w('SBox', 'Item', { at: [0, 0, 160, 22], pack_allocate_h: 0, pack_expand_x: 1, pack_fill_x: 1, clip: 0 }, [
  fill('bg0', LIGHT), fill('bg1', DARK), fill('bgf', BLUE, lit),
  image('dot', [5, 9.5, 2.59, 3], P + 'dot.png', { visible_condition: 1, visible_compare: 1 }),
  text('label', [12, 1, 140, 20], { packable: 1, pack_pad_left: 4, pack_expand_x: 1, pack_fill_x: 1, visible_compare: 2 }),
  text('labelf', [12, 1, 140, 20], { packable: 1, pack_pad_left: 4, pack_expand_x: 1, pack_fill_x: 1, ...lit, text_color: BLACK })]);
const choice = w('OptionMenu', 'Choice', { has_script: 1, at: [220, 3, 216, 18], cursor_align_x: 0.95 }, [
  field('bg', 'pulldown_btn.png', { visible_compare: 10 }), field('bgf', 'pulldown_btn_over.png', { visible_condition: 2, visible_compare: 10 }),
  field('bga', 'pulldown_btn_over.png', { visible_condition: 1, visible_compare: 9 }), field('bgi', 'pulldown_btn_i.png', dull),
  text('label', [8, 0, 186, 18], { align: RIGHT }),
  w('SBox', 'popup', { packable: 0, at: [0, 0, 200, 26], clip: 0 }, [shadow([0, 0, 200, 26]),
    w('VBox', 'vbox', { pack_pad_left: 4, pack_pad_right: 4, pack_pad_top: 4, pack_pad_bottom: 4, pack_expand_x: 1, pack_fill_x: 1, at: [4, 4, 192, 18], clip: 0 })])]);
const number = (name, at, colour, ink) => w('SBox', name, { pack_expand_y: 1, pack_fill_y: 1, pack_allocate_w: 0, at, clip: 0 }, [
  w('ColorFace', 'bg', { opacity: 0.9, colour }),
  text('label', [4, 0, at[2] - 8, 24], { text_color: ink, align: RIGHT })]);
const slider = w('ScaleBar', 'Slider', { has_script: 1, at: [220, 3, 216, 18], cursor_align_x: 0.96 }, [
  w('FrameImageFace', 'bg', { at: [0, 0, 198, 18], image_path: P + 'pulldown_base.png' }),
  text('label', [5, 0, 188, 18], { align: RIGHT }),
  w('Composite', 'Composite', { is_face: 1, can_focus: 1, at: [198, 0, 18, 18] }, [
    image('bg', [0, 0, 18, 18], P + 'pulldown_slider.png', { visible_compare: 2 }), image('bgf', [0, 0, 18, 18], P + 'pulldown_slider_over.png', lit),
    image('bgi', [0, 0, 18, 18], P + 'pulldown_slider_i.png', dull)]),
  w('SBox', 'popup', { at: [-5, 18, 225, 32], clip: 0 }, [shadow([0, 0, 225, 32]),
    w('HBox', 'base', { pack_pad_left: 4, pack_pad_right: 4, pack_pad_top: 4, pack_pad_bottom: 4, at: [4, 4, 217, 24], clip: 0 }, [
      number('value', [0, 0, 50, 24], BLUE, BLACK), number('min', [50, 0, 34, 24], DARK, INK),
      w('SBox', 'bar', { pack_expand_y: 1, pack_fill_y: 1, at: [84, 0, 96, 24], clip: 0 }, [
        fill('bg', LIGHT), fill('bg0', DARK, { at: [4, 9, 88, 6] }), fill('bar', BLUE, { at: [4, 9, 8, 6] }), image('curval', [40, 4, 4, 2], P + 'dot.png'),
        w('Composite', 'pinch', { at: [68, 0, 9, 32] }, [image('bg', [-7.5, 16, 24, 24], P + 'cursor.png')])]),
      number('max', [180, 0, 37, 24], DARK, INK)])])]);
// A car: its picture as in the garage.
const car = w('Composite', 'Car', { has_script: 1, can_focus: 1, at: [0, 0, 86, 66], cursor_align_y: 0.75 }, [
  fill('bg', LIGHT), image('picture', [3, 1, 80, 61], ''),
  w('FrameImageFace', 'frame', { ...lit, at: [0, 0, 86, 66], tl_image_path: G + 'test/fr_focus.png', frame_width: 4, frame_height: 4 })]);
// A seek bar: its times, the bar and the knob on it; over the bar lie the places the mouse can press.
const seek = w('Composite', 'Seek', { at: [0, 0, 440, 24] }, [
  text('left', [0, 2, 48, 20], { align: RIGHT }), text('right', [392, 2, 48, 20]),
  w('ColorFace', 'track', { at: [52, 9, 336, 6], colour: DARK }), w('ColorFace', 'bar', { at: [52, 9, 8, 6], colour: BLUE }),
  w('ColorFace', 'knob', { at: [52, 4, 4, 16], colour: [INK] })]);
const segment = w('Composite', 'Segment', { has_script: 1, can_focus: 1, at: [0, 0, 9, 24], cursor_align_y: 0.75 }, []);
// A button that is a picture, such as play.
const icon = w('Composite', 'Icon', { has_script: 1, can_focus: 1, at: [0, 0, 64, 40], cursor_align_y: 0.75 }, [
  fill('bg', LIGHT), fill('bgf', BLUE, lit), image('picture', [20, 8, 24, 24], '')]);
// A place on a map: its own picture while it is chosen, and its name at its foot, on orange then.
const small = { align: CENTRE, scale_x: 0.8, scale_y: 0.8 };
const place = w('Composite', 'Place', { has_script: 1, can_focus: 1, at: [0, 0, 60, 40], cursor_align_x: 0.95, cursor_align_y: 0.5 }, [
  image('mark', [0, 0, 60, 40], '', lit), fill('plate', CHOSEN, { ...lit, at: [0, 38, 60, 12] }),
  text('shade', [1, 39, 120, 13], { ...small, text_color: BLACK }), text('label', [0, 38, 120, 13], { ...small, text_color: WHITE })]);
// A card of a hall's row: framed in the middle, veiled at a side, with the best result's trophy over its corner.
const flyer = w('Composite', 'Flyer', { has_script: 1, can_focus: 1, at: [0, 0, 316, 140], cursor_align_x: 0.95, cursor_align_y: 0.9 }, [
  w('ColorFace', 'frame', { at: [-2, -2, 320, 144], colour: CHOSEN }), w('ColorFace', 'edge', { at: [-1, -1, 192, 86], colour: [EDGE] }),
  image('picture', [0, 0, 316, 140], ''),
  w('ColorFace', 'veil', { at: [0, 0, 316, 140], colour: [[5, 7, 12, 150]] }), image('badge', [248, 3, 64, 38], '')]);
const canvas = w('Composite', 'Canvas', { at: [0, 0, 440, 100], clip: 1 });
const button = w('Composite', 'Button', { has_script: 1, can_focus: 1, at: [0, 0, 90, 22], cursor_align_y: 0.75 }, [
  fill('bg', LIGHT), fill('bgf', BLUE, lit), text('label', [4, 0, 82, 22], { align: CENTRE, visible_compare: 2 }), text('labelf', [4, 0, 82, 22], { ...lit, align: CENTRE, text_color: BLACK })]);

const page = w('RootWindow', 'PageRoot', { has_script: 1 }, [
  w('ColorFace', 'back', { colour: [[40, 42, 46, 255], [40, 42, 46, 255], [10, 10, 12, 255], [10, 10, 12, 255]] }),
  image('photo', [0, 0, 480, 272], '', { visible: 0 }), w('ColorFace', 'shade', { colour: [[0, 0, 0, 150]], visible: 0 }),
  // The car of the page, over its background and under all else, with its line of text.
  w('Composite', 'Podium', { at: [0, 0, 480, 272] }),
  text('Note', [18, 224, 444, 18], { text_color: [154, 160, 166, 255], scale_x: 0.9, scale_y: 0.9, visible: 0 }),
  // What a map draws: under its places, and over them what belongs to the chosen one.
  w('Composite', 'Sheet', { at: [0, 0, 480, 272] }),
  w('Composite', 'Stage', { at: [0, 0, 480, 272] }),
  w('Composite', 'Cover', { at: [0, 0, 480, 272] }),
  // The narrow frame of a page that fills the screen, in place of `head`.
  w('Composite', 'Bands', { at: [0, 0, 480, 272], visible: 0 }, [
    w('ColorFace', 'top', { at: [0, 0, 480, 26], colour: BAND }), w('ColorFace', 'under', { at: [0, 26, 480, 1], colour: [EDGE] }),
    w('ColorFace', 'foot', { at: [0, 252, 480, 20], colour: BAND }), w('ColorFace', 'over', { at: [0, 251, 480, 1], colour: [EDGE] })]),
  image('head', [0, 0, 480, 40], G + 'panel/arc_head.png'),
  text('Title', [22, 9, 250, 24], { scale_x: 1.25, scale_y: 1.25 }), text('Subtitle', [284, 11, 148, 22], { align: RIGHT }),
  w('Composite', 'Back', { has_script: 1, can_focus: 1, at: [444, 11, 20, 20] }, [image('bg', [0, 0, 20, 20], G + 'button/close_S.png')]),
  w('Composite', 'List', { at: [20, 44, 440, 200], clip: 1 }),
  w('Composite', 'Bar', { at: [465, 44, 4, 200], visible: 0 }, [fill('bg', DARK), fill('part', [INK], { at: [0, 0, 4, 40] })]),
  text('Help', [20, 247, 440, 20], { align: CENTRE }),
  // Under a card row: the middle card's name and its place; at the screen's edges, that there are more.
  text('Caption', [40, 202, 400, 20], { align: CENTRE, text_color: WHITE, scale_x: 1.25, scale_y: 1.25, visible: 0 }),
  text('Count', [40, 223, 400, 14], { ...small, visible: 0 }),
  image('Before', [6, 105, 28, 40], '', { visible: 0 }), image('After', [446, 105, 28, 40], '', { visible: 0 }),
  w('Composite', 'hidden', { visible: 0, at: [0, 0, 480, 272] }, [row, cellRow, holder, option, choice, slider, car, canvas, seek, segment, icon, place, flyer, w('SceneFace', 'Scene'),
    text('Text', [0, 0, 100, 20]), w('ColorFace', 'Rect', { colour: [INK] }), image('Image', [0, 0, 10, 10], ''),
    image('Dots', [0, 0, 440, 4], G + 'option/dot.png')])]);

const ask = w('RootWindow', 'AskRoot', { has_script: 1 }, [
  w('ColorFace', 'veil', { colour: [[0, 0, 0, 150]] }),
  w('Composite', 'Box', { at: [80, 60, 320, 140] }, [
    w('ColorFace', 'bg', { colour: [[52, 54, 58, 255], [52, 54, 58, 255], [20, 21, 24, 255], [20, 21, 24, 255]], MColorFace_shadow_dx: 2, MColorFace_shadow_dy: 2,
      MColorFace_umbra_color: [0, 0, 0, 101] }),
    text('Title', [12, 6, 296, 20]),
    w('Composite', 'Buttons', { at: [10, 110, 300, 22] })]),
  w('Composite', 'hidden', { visible: 0, at: [0, 0, 480, 272] }, [button, text('Text', [0, 0, 300, 18])])]);

export const pageProject = w('Project', 'GtmodProject', { has_script: 1 }, [page, ask]) + '\n';
