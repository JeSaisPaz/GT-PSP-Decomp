// What gtts:gameplay says of the game's courses (runtime/mod/gtts/race_state.ts), run as plain TypeScript.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';

test('courses() gives each name as it is written, also the one the disc has encoded twice', () => {
  // As textdata/gt5m/courselist.xml has them: "Côte" went to UTF-8, was read as Latin-1 and went to UTF-8 again.
  const twice = Buffer.from("Côte d'Azur").toString('latin1');
  const entry = (menu_name) => ({ menu_name, length: { toFloat: () => ({ toInt: () => 100 }) } });
  const data = { array: Object.assign(['a', 'b'], { size: 2 }), map: { a: entry(twice), b: entry('Autumn Ring') } };
  const live = load('race_state.ts', {
    'main::pdiapp::XmlUtil::loadCourseMap': () => data,
    'main::gtengine::MSpecDB::getCourseLabel': (code) => code,
    'main::gtengine::MSpecDB::getCourseCode': (label) => label,
    'main::gtengine::MSpecDB::getCourseCondition': () => 0,
    'main::gtengine::CourseCondition::DIRT': 1, 'main::gtengine::CourseCondition::SNOW': 2,
    'gtts:std::text_replace': (s, what, with_) => s.replace(what, with_),
    'gtts:events::success': (value) => value,
  });
  assert.deepEqual(live.courses().map((c) => c.name), ["Côte d'Azur", 'Autumn Ring']);
});
