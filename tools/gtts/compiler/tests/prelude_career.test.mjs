// The credits of gtts:career (runtime/mod/gtts/career.ts), run as plain TypeScript.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { load } from './game.mjs';

Object.defineProperty(Number.prototype, 'toInt', { configurable: true, value() { return Math.trunc(this); } });

/** addCredits() for a player with `cash`. */
function bank(cash) {
  const player = { cash };
  const names = {
    'main::GlobalStatus::checkout': () => ({ user_profile: player, config: { cash_limit: 99000000 } }),
    'main::GlobalStatus::game_context': {}, 'gtts:ui::trace': () => {}, 'gtts:tiles::root': null,
  };
  for (const [name, value] of Object.entries(load('events.ts'))) names['gtts:events::' + name] = value;
  names['gtts:events::careerStands'] = () => true;
  const { addCredits } = load('career.ts', names);
  return (delta) => { const r = addCredits(delta); return [r.ok ? r.value : r.code, player.cash]; };
}

test('adding stops at the most the game knows, however much is added; more than there is, is not taken', () => {
  for (const [cash, delta, answer, left = answer] of [
    [500, 1000, 1500], [500, -500, 0], [500, 0, 500], [500, -501, 'invalid_credits', 500], [500, 1.5, 'invalid_credits', 500],
    [0, 1000000000, 99000000], [98999999, 2, 99000000], [99000000, 1000000, 99000000], [99000000, 2147483647, 99000000],
    // A balance from elsewhere above the most stays, and can be spent.
    [120000000, 5, 120000000], [120000000, -5, 119999995],
  ]) assert.deepEqual(bank(cash)(delta), [answer, left], `${cash} ${delta}`);
});
