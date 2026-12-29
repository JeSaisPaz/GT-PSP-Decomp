// What a function of the library answers, written once more in plain JavaScript: the tests of the library's own
// scripts (tools/gtts/compiler/tests/prelude_*.test.mjs) compare against it.

const CAR_RE = /^[A-Za-z0-9_.-]{1,64}$/;

import { createPagesDouble } from './pages_double.mjs';

export function createCarsDouble() {
  const known = new Map([['car_compact', 'Compact'], ['car_sport', 'Sport']]);
  const specs = new Map([
    ['car_compact', {
      carId: 'car_compact', name: 'Compact', price: 10000, sellPrice: 2500, year: 1995,
      countryCode: 'JP', makerLabel: 'maker', tunerLabel: 'maker', category: 0,
      powerPs: 120, torque: '15.0', massKg: 1050, lengthMm: 3850, widthMm: 1690, heightMm: 1380,
      drivetrain: 'FF', displacement: '1595',
    }],
    ['car_sport', {
      carId: 'car_sport', name: 'Sport', price: 11000, sellPrice: 2750, year: 1995,
      countryCode: 'JP', makerLabel: 'maker', tunerLabel: 'maker', category: 0,
      powerPs: 160, torque: '15.0', massKg: 1150, lengthMm: 4050, widthMm: 1690, heightMm: 1380,
      drivetrain: 'FR', displacement: '1595',
    }],
  ]);
  const garage = ['car_compact'];
  let current = 'car_compact';
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const record = (op, r) => { calls.push({ op, ok: r.ok, ...(r.ok ? {} : { code: r.code }) }); return r; };
  const checkId = (carId) => typeof carId === 'string' && CAR_RE.test(carId) ? null : err('invalid_car_id', 'invalid carId: ' + String(carId));
  return {
    calls,
    module: {
      garageCars() {
        const r = { ok: true, value: { carIds: [...garage], count: garage.length } };
        return record('garageCars', r);
      },
      currentCar() {
        const r = { ok: true, value: { carId: current, name: known.get(current) || '', colour: 0 } };
        return record('currentCar', r);
      },
      // Each car in the garage stands there in its first colour.
      selectCar(carId, colour) {
        let r = checkId(carId);
        if (!r && !known.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r && colour !== undefined && colour !== null && ![0, 1].includes(colour)) r = err('invalid_colour', 'no such colour of ' + carId);
        if (!r && (!garage.includes(carId) || colour === 1)) r = err('car_not_in_garage', 'car not in garage: ' + carId);
        if (!r) { current = carId; r = { ok: true, value: null }; }
        return record('selectCar', r);
      },
      addGarageCar(carId) {
        let r = checkId(carId);
        if (!r && !known.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r && garage.includes(carId)) r = err('car_already_in_garage', 'car already in garage: ' + carId);
        if (!r && garage.length >= 4) r = err('garage_full', 'garage is full');
        if (!r) { garage.push(carId); r = { ok: true, value: null }; }
        return record('addGarageCar', r);
      },
      removeGarageCar(carId) {
        let r = checkId(carId);
        if (!r && !garage.includes(carId)) r = err('car_not_in_garage', 'car not in garage: ' + carId);
        if (!r) {
          const idx = garage.indexOf(carId);
          garage.splice(idx, 1);
          if (current === carId) current = '';
          r = { ok: true, value: null };
        }
        return record('removeGarageCar', r);
      },
      carSpec(carId) {
        let r = checkId(carId);
        if (!r && !specs.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r) r = { ok: true, value: { ...specs.get(carId) } };
        return record('carSpec', r);
      },
      carPrice(carId) {
        let r = checkId(carId);
        if (!r && !specs.has(carId)) r = err('unknown_car', 'unknown car: ' + carId);
        if (!r) r = { ok: true, value: specs.get(carId).price };
        return record('carPrice', r);
      },
    },
  };
}

const UI_MAX_ID = 32;
const UI_MAX_TEXT = 256;
const UI_BUTTONS = ['up', 'down', 'left', 'right', 'cross', 'circle', 'square', 'triangle', 'start', 'select', 'l', 'r'];

// `pictures`: the names of the pictures the mod ships.
export function createUiDouble({ pictures = ['trophy'] } = {}) {
  const calls = [];
  const err = (code, message) => ({ ok: false, code, message });
  const ok = (value) => ({ ok: true, value });
  const record = (res, op, ...extra) => {
    calls.push({ op, extra, ok: res.ok, code: res.ok ? undefined : res.code });
    return res;
  };

  function validId(id) {
    return typeof id === 'string' && id.length >= 1 && id.length <= UI_MAX_ID && /^[a-z0-9][a-z0-9_.-]*$/.test(id);
  }
  function checkId(field, id) {
    return validId(id) ? null : err('invalid_id', field + ' must match [a-z0-9][a-z0-9_.-]{0,31}');
  }
  function checkText(field, text) {
    if (typeof text !== 'string' || text.trim().length === 0) return err('invalid_message', field + ' must not be empty');
    if (text.length > UI_MAX_TEXT) return err('text_too_long', field + ' must be at most 256 characters');
    return null;
  }
  function validPageTarget(page, target) {
    if (typeof target !== 'string' || !target.startsWith('line:')) return false;
    const digits = target.slice(5);
    if (!/^\d+$/.test(digits)) return false;
    return Number(digits) < page.lines.length;
  }

  const hud = [];
  const notifications = [];
  const messages = [];
  const dialogs = [];
  let nextDialog = 1;
  const pages = new Map();
  const menus = new Map();
  const lists = new Map();
  const actions = [];
  let nextAction = 1;
  const recordedPages = {};
  for (const [op, run] of Object.entries(createPagesDouble({ picture: (name) => pictures.includes(name), car: () => true }).module)) {
    recordedPages[op] = (...args) => {
      const res = run(...args);
      calls.push({ op, extra: args, ok: res?.ok ?? true, code: res?.code });
      return res;
    };
  }
  const drawn = [];
  const state = { inMenu: true };  // set to false for a call outside of a menu's handler
  const tiles = [];

  function invokeActions(kind, containerId, itemId, index) {
    for (const entry of [...actions]) {
      if (entry.kind !== kind || entry.containerId !== containerId) continue;
      const result = typeof entry.handler === 'function'
        ? entry.handler({ kind, containerId, itemId, index })
        : err('invalid_handler', 'handler was cleared');
      if (!result || result.ok !== true) {
        calls.push({ op: 'actionError', ok: false, code: result && result.code ? result.code : 'handler_error' });
      }
    }
  }
  function registerAction(kind, containerId, handler, op) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      if (typeof handler !== 'function') return err('invalid_handler', 'handler must be callable');
      const id = nextAction++;
      actions.push({ id, kind, containerId, handler });
      return ok(id);
    })();
    return record(res, op, containerId);
  }

  function findPage(id) { return pages.get(id) || null; }
  function findMenu(id) { return menus.get(id) || null; }
  function findList(id) { return lists.get(id) || null; }

  function setHudText(id, text) {
    const res = (() => {
      const bad = checkId('id', id) || checkText('text', text);
      if (bad) return bad;
      const slot = hud.find((s) => s.id === id);
      if (slot) slot.text = text;
      else hud.push({ id, text });
      return ok(null);
    })();
    return record(res, 'setHudText', id, text);
  }
  function clearHudText(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const index = hud.findIndex((s) => s.id === id);
      if (index < 0) return err('unknown_hud', 'unknown HUD slot: ' + id);
      hud.splice(index, 1);
      return ok(null);
    })();
    return record(res, 'clearHudText', id);
  }
  function notify(message) {
    const res = (() => {
      // The game counts the bytes of the text. It also refuses outside the main menu (unavailable).
      if (typeof message !== 'string' || /^ *$/.test(message)) return err('invalid_message', 'notify takes a text of 1 to 256 characters');
      if (Buffer.byteLength(message) > UI_MAX_TEXT) return err('text_too_long', 'notify takes a text of 1 to 256 characters');
      notifications.push(message);
      return ok(null);
    })();
    return record(res, 'notify', message);
  }
  function showMessage(title, message) {
    const res = (() => {
      const bad = checkText('title', title) || checkText('message', message);
      if (bad) return bad;
      messages.push({ title, message });
      return ok(null);
    })();
    return record(res, 'showMessage', title, message);
  }
  function confirm(title, message, confirmLabel, cancelLabel) {
    const res = (() => {
      const bad = checkText('title', title) || checkText('message', message) ||
        checkText('confirmLabel', confirmLabel) || checkText('cancelLabel', cancelLabel);
      if (bad) return bad;
      let pending = 0;
      for (const d of dialogs) if (d.status === 'pending') pending++;
      if (pending >= 4) return err('dialog_limit', 'at most 4 dialogs may be pending');
      const id = 'dialog-' + (nextDialog++);
      dialogs.push({ id, status: 'pending' });
      return ok(id);
    })();
    return record(res, 'confirm', title, message);
  }
  function dialogResult(dialogId) {
    const res = (() => {
      const bad = checkId('dialogId', dialogId);
      if (bad) return bad;
      const dialog = dialogs.find((d) => d.id === dialogId);
      if (!dialog) return err('unknown_dialog', 'unknown dialog: ' + dialogId);
      return ok({ id: dialog.id, status: dialog.status });
    })();
    return record(res, 'dialogResult', dialogId);
  }
  function closeDialog(dialogId) {
    const res = (() => {
      const bad = checkId('dialogId', dialogId);
      if (bad) return bad;
      const dialog = dialogs.find((d) => d.id === dialogId);
      if (!dialog) return err('unknown_dialog', 'unknown dialog: ' + dialogId);
      if (dialog.status === 'pending') dialog.status = 'cancelled';
      return ok(null);
    })();
    return record(res, 'closeDialog', dialogId);
  }
  function definePage(spec) {
    const res = (() => {
      if (!spec || typeof spec !== 'object') return err('invalid_page', 'page spec must be an object');
      const bad = checkId('page id', spec.id);
      if (bad) return bad;
      const badTitle = checkText('page title', spec.title);
      if (badTitle) return badTitle;
      if (!Array.isArray(spec.lines) || spec.lines.length < 1 || spec.lines.length > 16) {
        return err('invalid_page', 'page must have 1 to 16 lines');
      }
      for (const line of spec.lines) {
        const badLine = checkText('page line', line);
        if (badLine) return badLine;
      }
      if (findPage(spec.id) || findMenu(spec.id)) return err('duplicate_page', 'id already defined: ' + spec.id);
      pages.set(spec.id, {
        id: spec.id,
        title: spec.title,
        lines: [...spec.lines],
        open: false,
        focus: null,
      });
      return ok(null);
    })();
    return record(res, 'definePage', spec && spec.id);
  }
  function showPage(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const page = findPage(id);
      if (!page) return err('unknown_page', 'unknown page: ' + id);
      if (!page.open) { page.open = true; page.focus = null; }
      return ok(null);
    })();
    return record(res, 'showPage', id);
  }
  function hidePage(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const page = findPage(id);
      if (!page) return err('unknown_page', 'unknown page: ' + id);
      if (!page.open) return err('page_not_open', 'page is not open: ' + id);
      page.open = false;
      page.focus = null;
      return ok(null);
    })();
    return record(res, 'hidePage', id);
  }
  function defineMenu(spec) {
    const res = (() => {
      if (!spec || typeof spec !== 'object') return err('invalid_menu', 'menu spec must be an object');
      const bad = checkId('menu id', spec.id);
      if (bad) return bad;
      const badTitle = checkText('menu title', spec.title);
      if (badTitle) return badTitle;
      if (!Array.isArray(spec.items) || spec.items.length < 1 || spec.items.length > 32) {
        return err('invalid_menu', 'menu must have 1 to 32 items');
      }
      const seen = new Set();
      for (const item of spec.items) {
        if (!item || typeof item !== 'object') return err('invalid_menu', 'menu item must be an object');
        const badId = checkId('menu item id', item.id);
        if (badId) return badId;
        const badLabel = checkText('menu item label', item.label);
        if (badLabel) return badLabel;
        if (seen.has(item.id)) return err('invalid_menu', 'duplicate menu item id: ' + item.id);
        seen.add(item.id);
      }
      if (findPage(spec.id) || findMenu(spec.id)) return err('duplicate_menu', 'id already defined: ' + spec.id);
      menus.set(spec.id, {
        id: spec.id,
        title: spec.title,
        items: spec.items.map((i) => ({ id: i.id, label: i.label, enabled: i.enabled !== false })),
        open: false,
        selected: 0,
        chosen: null,
        focus: null,
      });
      return ok(null);
    })();
    return record(res, 'defineMenu', spec && spec.id);
  }
  function showMenu(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) { menu.open = true; menu.selected = 0; menu.chosen = null; menu.focus = null; }
      return ok(null);
    })();
    return record(res, 'showMenu', id);
  }
  function hideMenu(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) return err('menu_not_open', 'menu is not open: ' + id);
      menu.open = false;
      menu.focus = null;
      return ok(null);
    })();
    return record(res, 'hideMenu', id);
  }
  function menuState(id) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      return ok({
        id: menu.id,
        title: menu.title,
        open: menu.open,
        items: menu.items.map((i) => ({ id: i.id, label: i.label, enabled: i.enabled })),
        selected: menu.selected,
        chosen: menu.chosen,
      });
    })();
    return record(res, 'menuState', id);
  }
  function selectMenuItem(id, index) {
    const res = (() => {
      const bad = checkId('id', id);
      if (bad) return bad;
      const menu = findMenu(id);
      if (!menu) return err('unknown_menu', 'unknown menu: ' + id);
      if (!menu.open) return err('menu_not_open', 'menu is not open: ' + id);
      if (!Number.isInteger(index) || index < 0 || index >= menu.items.length) {
        return err('index_out_of_range', 'menu index out of range: ' + String(index));
      }
      if (!menu.items[index].enabled) {
        return err('item_disabled', 'menu item is disabled: ' + menu.items[index].id);
      }
      const previous = menu.selected;
      menu.selected = index;
      menu.chosen = menu.items[index].id;
      if (previous !== index) invokeActions('change', menu.id, menu.items[index].id, index);
      invokeActions('select', menu.id, menu.items[index].id, index);
      return ok(null);
    })();
    return record(res, 'selectMenuItem', id, index);
  }
  function setFocus(containerId, targetId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) {
        if (!page.open) return err('page_not_open', 'page is not open: ' + containerId);
        if (!validPageTarget(page, targetId)) return err('unknown_target', 'unknown page target: ' + String(targetId));
        page.focus = targetId;
        return ok(null);
      }
      const menu = findMenu(containerId);
      if (menu) {
        if (!menu.open) return err('menu_not_open', 'menu is not open: ' + containerId);
        if (!menu.items.some((i) => i.id === targetId)) return err('unknown_target', 'unknown menu target: ' + String(targetId));
        menu.focus = targetId;
        return ok(null);
      }
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'setFocus', containerId, targetId);
  }
  function focused(containerId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) return ok(page.focus);
      const menu = findMenu(containerId);
      if (menu) return ok(menu.focus);
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'focused', containerId);
  }
  function isButtonPressed(button) {
    const res = (typeof button === 'string' && UI_BUTTONS.includes(button))
      ? ok(false)
      : err('unknown_button', 'unknown button: ' + String(button));
    return record(res, 'isButtonPressed', button);
  }
  function isButtonHeld(button) {
    const res = (typeof button === 'string' && UI_BUTTONS.includes(button))
      ? ok(false)
      : err('unknown_button', 'unknown button: ' + String(button));
    return record(res, 'isButtonHeld', button);
  }
  function setListItems(listId, items) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      if (!Array.isArray(items) || items.length < 1 || items.length > 32) {
        return err('invalid_list', 'list must have 1 to 32 items');
      }
      const seen = new Set();
      const copy = [];
      for (const item of items) {
        if (!item || typeof item !== 'object') return err('invalid_list', 'list item must be an object');
        const badId = checkId('list item id', item.id);
        if (badId) return badId;
        const badLabel = checkText('list item label', item.label);
        if (badLabel) return badLabel;
        if (seen.has(item.id)) return err('invalid_list', 'duplicate list item id: ' + item.id);
        seen.add(item.id);
        copy.push({ id: item.id, label: item.label });
      }
      let list = findList(listId);
      if (list) {
        list.items = copy;
        if (list.selected >= copy.length) list.selected = 0;
      } else {
        list = { id: listId, items: copy, selected: 0 };
        lists.set(listId, list);
      }
      return ok(null);
    })();
    return record(res, 'setListItems', listId);
  }
  function selectListItem(listId, index) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      const list = findList(listId);
      if (!list) return err('unknown_list', 'unknown list: ' + listId);
      if (!Number.isInteger(index) || index < 0 || index >= list.items.length) {
        return err('index_out_of_range', 'list index out of range: ' + String(index));
      }
      const previous = list.selected;
      list.selected = index;
      if (previous !== index) invokeActions('change', list.id, list.items[index].id, index);
      invokeActions('select', list.id, list.items[index].id, index);
      return ok(null);
    })();
    return record(res, 'selectListItem', listId, index);
  }
  function selectedListItem(listId) {
    const res = (() => {
      const bad = checkId('listId', listId);
      if (bad) return bad;
      const list = findList(listId);
      if (!list) return err('unknown_list', 'unknown list: ' + listId);
      return ok(list.selected);
    })();
    return record(res, 'selectedListItem', listId);
  }
  function onSelect(containerId, handler) { return registerAction('select', containerId, handler, 'onSelect'); }
  function onChange(containerId, handler) { return registerAction('change', containerId, handler, 'onChange'); }
  function onBack(containerId, handler) { return registerAction('back', containerId, handler, 'onBack'); }
  function back(containerId) {
    const res = (() => {
      const bad = checkId('containerId', containerId);
      if (bad) return bad;
      const page = findPage(containerId);
      if (page) {
        if (!page.open) return err('page_not_open', 'page is not open: ' + containerId);
        invokeActions('back', page.id, '', 0);
        return ok(null);
      }
      const menu = findMenu(containerId);
      if (menu) {
        if (!menu.open) return err('menu_not_open', 'menu is not open: ' + containerId);
        invokeActions('back', menu.id, '', 0);
        return ok(null);
      }
      return err('unknown_container', 'unknown container: ' + containerId);
    })();
    return record(res, 'back', containerId);
  }

  // The live script takes a literal, not an object of a mod's own class.
  const isMap = (value) => value !== null && typeof value === 'object' && Object.getPrototypeOf(value) === Object.prototype;
  const known = (picture) => pictures.includes(picture) ? null : err('unknown_picture', 'the mod has no picture ' + picture);

  function drawPicture(placement) {
    const res = (() => {
      if (!isMap(placement) || typeof placement.id !== 'string' || typeof placement.picture !== 'string') {
        return err('invalid_id', 'id and picture must be texts');
      }
      const { id, picture, x, y, width, height } = placement;
      if (![x, y, width, height].every(Number.isInteger)) return err('invalid_placement', 'x, y, width and height must be int');
      const badId = checkId('id', id) || checkId('picture', picture);
      if (badId) return badId;
      if (x < 0 || y < 0 || width < 1 || height < 1 || x + width > 480 || y + height > 272) {
        return err('invalid_placement', 'a picture must lie inside the screen of 480x272');
      }
      const missing = known(picture);
      if (missing) return missing;
      if (!state.inMenu) return err('not_in_menu', 'pictures can be drawn while a menu_open or tile_press handler runs, outside of races');
      const at = drawn.findIndex((p) => p.id === id);
      const others = drawn.filter((p) => p.id !== id);
      const large = (p) => p.width > 240 || p.height > 136;
      if (others.length >= 8 || (large({ width, height }) && others.some(large))) {
        return err('picture_limit', 'at most 8 pictures per mod on a page, one of them larger than 240x136');
      }
      drawn.splice(at < 0 ? drawn.length : at, 1, { id, picture, x, y, width, height });
      return ok(null);
    })();
    return record(res, 'drawPicture', placement && placement.id);
  }

  function clearPicture(id) {
    const res = (() => {
      const badId = checkId('id', id);
      if (badId) return badId;
      const at = drawn.findIndex((p) => p.id === id);
      if (at < 0) return err('unknown_drawing', 'no picture is drawn as ' + id);
      drawn.splice(at, 1);
      return ok(null);
    })();
    return record(res, 'clearPicture', id);
  }

  function registerMenuTile(spec) {
    const res = (() => {
      if (!isMap(spec) || ![spec.id, spec.title].every((t) => typeof t === 'string')) {
        return err('invalid_tile', 'id and title must be texts');
      }
      const { id, title } = spec;
      const subtitle = spec.subtitle ?? '', picture = spec.picture ?? '@default';
      if (![subtitle, picture].every((t) => typeof t === 'string')) return err('invalid_tile', 'subtitle and picture must be texts');
      const badId = checkId('tile id', id);
      if (badId) return badId;
      if (title.trim() === '') return err('invalid_message', 'tile title must not be empty');
      if (Buffer.byteLength(title) > 32 || Buffer.byteLength(subtitle) > 40) {
        return err('text_too_long', "a tile's title has at most 32 bytes and its subtitle 40");
      }
      const missing = picture === '@default' ? null : checkId('picture', picture) || known(picture);
      if (missing) return missing;
      if (tiles.some((t) => t.id === id)) return err('duplicate_tile', 'tile already registered: ' + id);
      if (tiles.length >= 8) return err('tile_limit', 'at most 8 tiles per mod');
      tiles.push({ id, title, subtitle, picture });
      return ok(null);
    })();
    return record(res, 'registerMenuTile', spec && spec.id);
  }

  function removeMenuTile(id) {
    const res = (() => {
      const badId = checkId('id', id);
      if (badId) return badId;
      const idx = tiles.findIndex((t) => t.id === id);
      if (idx < 0) return err('unknown_tile', 'unknown tile: ' + id);
      tiles.splice(idx, 1);
      return ok(null);
    })();
    return record(res, 'removeMenuTile', id);
  }

  function menuTiles() {
    return record(ok(tiles.map((t) => ({ ...t }))), 'menuTiles');
  }

  return {
    calls,
    state,
    module: {
      setHudText,
      clearHudText,
      notify,
      showMessage,
      confirm,
      dialogResult,
      closeDialog,
      definePage,
      showPage,
      hidePage,
      defineMenu,
      showMenu,
      hideMenu,
      menuState,
      selectMenuItem,
      setFocus,
      focused,
      isButtonPressed,
      isButtonHeld,
      setListItems,
      selectListItem,
      selectedListItem,
      onSelect,
      onChange,
      onBack,
      back,
      drawPicture,
      clearPicture,
      registerMenuTile,
      removeMenuTile,
      menuTiles,
      ...recordedPages,
    },
  };
}
