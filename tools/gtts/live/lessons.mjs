// The launcher's lessons for run.py: `list` prints them as JSON, `passed <id>` reads a run's lines as a JSON list
// and prints whether they do the mission. Needs node --experimental-strip-types.
import { readFileSync } from 'node:fs';
import { LESSONS, lessonById } from '../../../rust/launcher/ui/src/learn/lessons.ts';

const [what, id] = process.argv.slice(2);
console.log(JSON.stringify(what === 'list'
  ? LESSONS.map(({ id, starter, solution }) => ({ id, starter, solution }))
  : lessonById(id).passed(JSON.parse(readFileSync(0, 'utf8')))));
