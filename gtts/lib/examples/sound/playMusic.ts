import { playMusic, tracks } from "gtts:sound";

export function run(): GttsExampleResult {
  const list = tracks();
  if (list.ok) playMusic(list.value[0].track, { fadeMs: 500 });
  return { ok: true, value: null };
}
