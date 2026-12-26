// Recompiled-VM (ground-truth oracle) engine adapter for direct function fixtures.
// Standalone gt_adhoc_run deliberately rejects --vm recompiled; this adapter requires
// a dedicated recompiled adhoc runner (GT_RECOMPILED_RUNNER or build/runtime/gt_adhoc_recomp_run).
import { runFixtureFixture } from './common.mjs';

export function runRecompiledFixture(fixturePath, opts = {}) {
  return runFixtureFixture('recompiled', fixturePath, opts);
}
