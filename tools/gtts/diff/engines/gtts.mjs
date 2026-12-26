// gtts-vm engine adapter for direct function-level fixtures.
import { runFixtureFixture } from './common.mjs';

export function runGttsFixture(fixturePath, opts = {}) {
  return runFixtureFixture('gtts', fixturePath, opts);
}
