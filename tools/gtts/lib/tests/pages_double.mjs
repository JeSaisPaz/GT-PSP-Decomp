// The pages of gtts:ui for the tests of mods without the game: the checks and the limits of runtime/mod/page_model.cpp
// and runtime/mod/api/host_ui.cpp. `drive` does what a player would.
const LIMITS = { pages: 8, items: 300, rows: 1000, columns: 8, options: 100, cars: 500, shapes: 64, places: 32, placeShapes: 16, flyers: 200, title: 64, text: 256, label: 1000, id: 64, input: 64, steps: 10000 };

const ok = (value) => ({ ok: true, value });
const err = (code, message) => ({ ok: false, code, message });
const isObject = (v) => v !== null && typeof v === 'object' && !Array.isArray(v);

class Refused extends Error {
  constructor(message, code = 'invalid_page') {
    super(message);
    this.code = code;
  }
}

// Reads the fields of an object as `Fields` of page_model.cpp does.
function reader(from, where) {
  const wrong = (name, what, code) => { throw new Refused(`${where}: ${name} ${what}`, code); };
  const get = (name) => from[name] ?? undefined;
  const checkText = (name, v, most) => {
    if (typeof v !== 'string') wrong(name, 'must be a text');
    if (Buffer.byteLength(v) > most) wrong(name, `is longer than ${most}`);
    return v;
  };
  const texts = (name, v, least, most) => {
    if (!Array.isArray(v) || v.length < least || v.length > most) wrong(name, `must be a list of ${least} to ${most} texts`);
    return v.map((t) => checkText(name, t, LIMITS.text));
  };
  return {
    wrong, get, texts,
    text(name, most = LIMITS.text) { if (get(name) !== undefined) checkText(name, get(name), most); },
    flag(name) { if (get(name) !== undefined && typeof get(name) !== 'boolean') wrong(name, 'must be true or false'); },
    integer(name, least, most) {
      const v = get(name);
      if (v !== undefined && (!Number.isInteger(v) || v < least || v > most)) wrong(name, `must be an int from ${least} to ${most}`);
    },
    number(name) { if (get(name) !== undefined && !(Math.abs(get(name)) <= 1e9)) wrong(name, 'must be a number'); },
    needs(...names) { for (const name of names) if (get(name) === undefined) wrong(name, 'is missing'); },
    handler(name, needed) {
      const v = get(name);
      if (v === undefined ? needed : typeof v !== 'function') wrong(name, 'must be a function');
    },
  };
}

function checkShape(shape, where, picture) {
  if (!isObject(shape)) throw new Refused(`${where}: must be an object`);
  const f = reader(shape, where);
  f.needs('x', 'y');
  for (const name of ['x', 'y', 'width', 'height', 'opacity']) f.number(name);
  if (shape.colour !== undefined && !/^#([0-9a-f]{6}|[0-9a-f]{8})$/i.test(shape.colour)) f.wrong('colour', 'must be "#rrggbb" or "#rrggbbaa"');
  if (shape.shape === 'text') {
    f.needs('text');
    f.text('text');
    f.integer('size', 6, 64);
    if (shape.width !== undefined && !(shape.width > 0 && shape.width <= 480)) f.wrong('width', 'must be from 1 to 480');
    if (shape.align !== undefined && !['left', 'centre', 'right'].includes(shape.align)) f.wrong('align', 'must be left, centre or right');
  } else if (shape.shape === 'rect' || shape.shape === 'picture') {
    if (![shape.width, shape.height].every((n) => n > 0 && n <= 480)) f.wrong('width', 'and height must be from 1 to 480');
    if (shape.opacity !== undefined && !(shape.opacity >= 0 && shape.opacity <= 1)) f.wrong('opacity', 'must be from 0 to 1');
    if (shape.shape === 'picture') picture(f, shape.picture);
  } else {
    f.wrong('shape', 'must be text, rect or picture');
  }
}

// `item` holds all fields, those of a change already in it.
function checkItem(item, known) {
  const f = reader(item, `item "${item.id}"`);
  const picture = (r, name) => {
    if (typeof name !== 'string') r.wrong('picture', 'must be a text');
    if (!known.picture(name)) throw new Refused(`the mod has no picture ${name}`, 'unknown_picture');
  };
  f.text('text', item.kind === 'label' ? LIMITS.label : LIMITS.text);
  f.text('help');
  f.flag('disabled');
  f.flag('hidden');
  const kinds = {
    button() { f.text('value'); if (item.picture !== undefined) picture(f, item.picture); f.handler('onPress', true); },
    toggle() { f.needs('on'); f.flag('on'); f.handler('onChange', true); },
    choice() {
      f.needs('options', 'index');
      const options = f.texts('options', item.options, 1, LIMITS.options);
      f.integer('index', 0, options.length - 1);
      f.handler('onChange', true);
    },
    slider() {
      f.needs('min', 'max', 'step', 'value');
      for (const name of ['min', 'max', 'step', 'value']) f.number(name);
      f.text('unit', 16);
      const { min, max, step, value } = item;
      if (!(min < max)) f.wrong('max', 'must be above min');
      if (!(step > 0 && step <= max - min && (max - min) / step <= LIMITS.steps)) f.wrong('step', `must cut the way from min to max into 1 to ${LIMITS.steps} parts`);
      if (!(value >= min && value <= max)) f.wrong('value', 'must be from min to max');
      f.handler('onChange', true);
    },
    input() {
      f.needs('value');
      f.integer('maxLength', 1, LIMITS.input);
      f.text('value');
      if ([...item.value].length > (item.maxLength ?? 32)) f.wrong('value', 'is longer than maxLength');
      f.handler('onChange', true);
    },
    label() {}, heading() {}, gap() {},
    picture() { picture(f, item.picture); f.integer('width', 1, 440); f.integer('height', 1, 200); },
    progress() { f.needs('value', 'max'); f.number('value'); f.number('max'); if (!(item.max > 0)) f.wrong('max', 'must be above 0'); },
    table() {
      f.needs('rows');
      if (item.head !== undefined) f.texts('head', item.head, 1, LIMITS.columns);
      if (!Array.isArray(item.rows) || item.rows.length > LIMITS.rows) f.wrong('rows', `must be a list of at most ${LIMITS.rows} rows`);
      for (const row of item.rows) f.texts('rows', row, 1, LIMITS.columns);
      f.integer('marked', -1, LIMITS.rows);
      f.handler('onPress', false);
    },
    cars() {
      f.needs('cars');
      f.handler('onPress', true);
      for (const car of f.texts('cars', item.cars, 0, LIMITS.cars)) if (!known.car(car)) throw new Refused('unknown car: ' + car, 'unknown_car');
    },
    canvas() {
      f.needs('width', 'height', 'draw');
      f.integer('width', 1, 440);
      f.integer('height', 1, 200);
      if (!Array.isArray(item.draw) || item.draw.length > LIMITS.shapes) f.wrong('draw', `must be a list of at most ${LIMITS.shapes} shapes`);
      item.draw.forEach((shape, i) => checkShape(shape, `item "${item.id}", shape ${i + 1}`, picture));
    },
    cards() {
      f.needs('cards');
      if (!Array.isArray(item.cards) || item.cards.length < 1 || item.cards.length > LIMITS.flyers) f.wrong('cards', `must be a list of 1 to ${LIMITS.flyers} cards`);
      const seen = new Set();
      item.cards.forEach((card, i) => {
        const where = `item "${item.id}", card ${i + 1}`;
        if (!isObject(card)) throw new Refused(`${where}: id is missing`);
        const c = reader(card, where);
        c.text('id', LIMITS.id);
        c.text('picture');
        c.text('title', LIMITS.title);
        c.text('help');
        c.text('badge');
        c.flag('disabled');
        if (!card.id) c.wrong('id', 'is missing');
        if (!card.picture) c.wrong('picture', 'is missing');
        if (seen.has(card.id)) c.wrong('id', 'is used twice');
        seen.add(card.id);
        picture(c, card.picture);
        if (card.badge) picture(c, card.badge);
      });
      if (item.chosen !== undefined && !item.cards.some((card) => card.id === item.chosen)) f.wrong('chosen', 'must be the id of a card');
      f.handler('onPress', true);
    },
    map() {
      f.needs('picture', 'places');
      picture(f, item.picture);
      f.flag('frame');
      const draws = (r, draw, most, where) => {
        if (draw === undefined) return;
        if (!Array.isArray(draw) || draw.length > most) r.wrong('draw', `must be a list of at most ${most} shapes`);
        draw.forEach((shape, i) => checkShape(shape, `${where}, shape ${i + 1}`, picture));
      };
      draws(f, item.draw, LIMITS.shapes, `item "${item.id}"`);
      if (!Array.isArray(item.places) || item.places.length < 1 || item.places.length > LIMITS.places) f.wrong('places', `must be a list of 1 to ${LIMITS.places} places`);
      const seen = new Set();
      item.places.forEach((place, i) => {
        const where = `item "${item.id}", place ${i + 1}`;
        if (!isObject(place)) throw new Refused(`${where}: id is missing`);
        const p = reader(place, where);
        p.text('id', LIMITS.id);
        p.text('label', LIMITS.title);
        p.text('help');
        p.text('picture');
        if (!place.id) p.wrong('id', 'is missing');
        p.needs('x', 'y', 'width', 'height');
        p.integer('x', 0, 479);
        p.integer('y', 0, 271);
        p.integer('width', 1, 480);
        p.integer('height', 1, 272);
        if (place.x + place.width > 480 || place.y + place.height > 272) p.wrong('width', 'and height must keep the place on the screen');
        if (seen.has(place.id)) p.wrong('id', 'is used twice');
        seen.add(place.id);
        if (place.picture) picture(p, place.picture);
        draws(p, place.draw, LIMITS.placeShapes, where);
      });
      if (item.chosen !== undefined && !item.places.some((place) => place.id === item.chosen)) f.wrong('chosen', 'must be the id of a place');
      f.handler('onChoose', false);
      f.handler('onPress', true);
    },
  };
  if (!Object.hasOwn(kinds, item.kind ?? '')) f.wrong('kind', item.kind === undefined ? 'is missing' : 'is none of the kinds of items');
  kinds[item.kind]();
}

const BOX = ['x', 'y', 'width', 'height'];
function checkCar(before, from, known, change) {
  if (!isObject(from)) throw new Refused('page: car must be an object');
  const f = reader(from, 'page: car');
  const next = { ...before, ...(f.get('carId') !== undefined && from.carId !== before?.carId ? { colour: 0 } : {}) };
  f.text('carId', LIMITS.id);
  f.integer('colour', 0, 255);
  f.text('text', LIMITS.title);
  if (next.width === undefined && BOX.some((name) => f.get(name) !== undefined)) f.needs(...BOX);
  f.integer('x', 0, 479);
  f.integer('y', 0, 271);
  f.integer('width', 120, 480);
  f.integer('height', 60, 272);
  for (const name of ['carId', 'colour', 'text', ...BOX]) if (f.get(name) !== undefined) next[name] = from[name];
  if (next.x + next.width > 480 || next.y + next.height > 272) f.wrong('width', 'and height must keep the car on the screen');
  if (!change && !next.carId) f.wrong('carId', 'is missing');
  if (next.carId && !known.car(next.carId)) throw new Refused('unknown car: ' + next.carId, 'unknown_car');
  return next.carId ? next : undefined;
}

function applyPage(page, from, known, change) {
  if (!isObject(from)) throw new Refused('the page must be an object');
  const f = reader(from, 'page');
  if (!change) f.needs('title', 'items');
  f.text('title', LIMITS.title);
  f.text('subtitle', LIMITS.title);
  f.text('help');
  f.text('background');
  f.integer('columns', 1, 3);
  if (from.background !== undefined && !['dark', 'menu'].includes(from.background) && !known.picture(from.background)) {
    throw new Refused('page: the background is neither "dark" nor "menu" nor a picture of the mod: ' + from.background, 'unknown_picture');
  }
  for (const name of ['onBack', 'onClose', 'onFrame']) f.handler(name, false);
  const next = { ...page, items: page.items.map((item) => ({ ...item })) };
  if (f.get('car') !== undefined) next.car = checkCar(page.car, from.car, known, change);
  for (const name of ['title', 'subtitle', 'help', 'background', 'columns', 'onBack', 'onClose', 'onFrame']) if (from[name] !== undefined) next[name] = from[name];
  if (from.items !== undefined) {
    if (!Array.isArray(from.items) || from.items.length > LIMITS.items) throw new Refused(`page: items must be a list of at most ${LIMITS.items}`);
    const seen = new Set();
    from.items.forEach((one, i) => {
      if (!isObject(one)) throw new Refused(`item ${i + 1} must be an object`);
      const id = one.id ?? (change ? '' : `item${i + 1}`);
      if (typeof id !== 'string' || id === '' || Buffer.byteLength(id) > LIMITS.id) {
        throw new Refused(one.id === undefined ? `item ${i + 1}: a change needs the id of the item` : `item ${i + 1}: id must be a text of 1 to ${LIMITS.id}`);
      }
      if (seen.has(id)) throw new Refused('two items have the id ' + id);
      seen.add(id);
      let item = next.items.find((it) => it.id === id);
      if (item && one.kind !== undefined && one.kind !== item.kind) throw new Refused(`item "${id}": kind cannot change`);
      if (!item) {
        if (next.items.length === LIMITS.items) throw new Refused(`page: more than ${LIMITS.items} items`);
        next.items.push(item = { id });
      }
      for (const [name, value] of Object.entries(one)) if (value !== undefined && value !== null) item[name] = value;
      checkItem(item, known);
    });
    if (next.items.length > 1 && next.items.some((item) => item.kind === 'map' || item.kind === 'cards')) throw new Refused('page: a map or a card row must be the only item');
  }
  if (from.focus !== undefined) {
    if (!next.items.some((item) => item.id === from.focus)) f.wrong('focus', 'must be the id of an item');
    next.focus = from.focus;
  }
  return next;
}

// `known.picture(name)`, `known.car(label)`; `texts`: {en: {key: text}, fr: {...}}.
export function createPagesDouble(known, texts = {}) {
  const pages = [];
  const state = { language: 'en', place: 'menu', question: null };
  let count = 0;
  const answer = (work) => {
    try {
      return ok(work());
    } catch (e) {
      if (e instanceof Refused) return err(e.code, e.message);
      throw e;
    }
  };
  const find = (id) => pages.findLastIndex((p) => id === undefined || id === null || p.id === id);
  const inMenu = () => { if (state.place !== 'menu') throw new Refused('a page opens in the menus only', 'not_in_menu'); };

  const module = {
    openPage: (page) => answer(() => {
      inMenu();
      if (pages.length === LIMITS.pages) throw new Refused(`a mod may have ${LIMITS.pages} pages open`, 'too_many_pages');
      const next = applyPage({ items: [], background: 'dark', columns: 1 }, page, known, false);
      next.id = 'page' + ++count;
      pages.push(next);
      return next.id;
    }),
    updatePage: (id, changes) => answer(() => {
      const at = id === undefined || id === null ? -1 : find(id);
      if (at < 0) throw new Refused('the mod has no such page open', 'unknown_page');
      pages[at] = applyPage(pages[at], changes, known, true);
      return null;
    }),
    closePage: (id) => answer(() => {
      const at = find(id);
      if (at < 0) throw new Refused('the mod has no such page open', 'unknown_page');
      const [page] = pages.splice(at, 1);
      page.onClose?.({});
      return null;
    }),
    ask: (question) => answer(() => {
      const bad = (message) => { throw new Refused(message, 'invalid_question'); };
      if (state.place !== 'menu' && state.place !== 'pause') throw new Refused('a question is asked in the menus and in a paused race only', 'not_in_menu');
      const fits = (t, most) => typeof t === 'string' && t !== '' && Buffer.byteLength(t) <= most;
      if (!isObject(question) || !fits(question.text, LIMITS.text)) bad(`text must be a text of 1 to ${LIMITS.text}`);
      if (question.title !== undefined && (typeof question.title !== 'string' || Buffer.byteLength(question.title) > LIMITS.title)) bad(`title must be a text of at most ${LIMITS.title}`);
      const buttons = question.buttons ?? ['OK'];
      if (!Array.isArray(buttons) || buttons.length < 1 || buttons.length > 4 || !buttons.every((b) => fits(b, LIMITS.title))) bad('buttons must be a list of 1 to 4 texts');
      if (question.onAnswer !== undefined && typeof question.onAnswer !== 'function') bad('question: onAnswer must be a function');
      if (state.question) throw new Refused('a question is open', 'busy');
      state.question = { ...question, buttons };
      return null;
    }),
    text: (key, values = []) => {
      if (typeof key !== 'string') return '';
      const found = texts[state.language]?.[key] ?? texts.en?.[key] ?? key;
      return found.replace(/\{([1-9])\}/g, (all, n) => values[n - 1] ?? all);
    },
    language: () => state.language,
  };
  const drive = {
    page: () => pages.at(-1),
    press(id, more = {}) { this.page().items.find((item) => item.id === id).onPress({ id, ...more }); },
    choose(id, place) { this.page().items.find((item) => item.id === id).onChoose?.({ id, place }); },
    change(id, name, value) {
      const item = this.page().items.find((it) => it.id === id);
      item[name] = value;
      item.onChange({ id, [name]: value });
    },
    back() { const page = this.page(); page.onBack ? page.onBack({}) : module.closePage(page.id); },
    answer(button) { const { onAnswer } = state.question; state.question = null; onAnswer?.({ button }); },
  };
  return { state, pages, drive, module };
}
