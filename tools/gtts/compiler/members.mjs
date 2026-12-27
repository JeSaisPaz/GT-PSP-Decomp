// The member rule of the game's mod loader (runtime/mod/script_mods.cpp), applied at build so that a
// mod it would skip does not build. A script may use the members its classes declare, those named
// like any of its texts (the keys of object literals), and these. The compiler tests keep the two
// lists equal to the loader's.
export const MEMBERS = new Set([
  'kind', 'menuId', 'language', 'courseId', 'prize', 'finished', 'position', 'time', 'ok', 'value', 'code',
  'message', 'size', 'push', 'pop', 'carId', 'name', 'price', 'sellPrice', 'year', 'countryCode',
  'makerLabel', 'tunerLabel', 'category', 'powerPs', 'torque', 'massKg', 'lengthMm', 'widthMm', 'heightMm',
  'drivetrain', 'displacement', 'aiSkill', 'startDelaySeconds', 'tileId', 'id', 'title', 'subtitle', 'picture',
]);

// Members of game objects that load or run code, or reach other objects: never, even under a class of
// the script's own.
export const RESERVED = new Set([
  'load', 'loadProject', 'require', 'eval', 'clearStatic', 'open', 'getClass', 'getParent', 'getModule',
  'findMember', 'getAttribute',
]);
