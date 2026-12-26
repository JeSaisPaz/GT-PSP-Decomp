// readable C VM engine adapter for direct function-level fixtures.
// Runs through gt_adhoc_run --vm readable (G3 redirect over the readable C VM) or a
// dedicated readable runner supplied via GT_READABLE_RUNNER / explicit `runner`.
import { runFixtureFixture } from './common.mjs';

export function runReadableFixture(fixturePath, opts = {}) {
  return runFixtureFixture('readable', fixturePath, opts);
}
