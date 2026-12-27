// gameplay.courses: the course menu's list, with the reverse layout after its course.
import { log } from "gtts:devtools";
import { courses } from "gtts:gameplay";

export function main(): void {
  const all = courses();
  if (all.ok) {
    const a = all.value[0];
    const b = all.value[1];
    log("courses " + all.value.length + " " + a.courseId + " " + a.name + " " + a.lengthMetres + " " + b.courseId + " " + b.reverse + " " + b.surface);
  }
}
