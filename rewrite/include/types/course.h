/* Shared course/track layout types (EU UCES01245 v2.00, guest 32-bit layout).
 * Consolidated from verified offsets in rewrite/r3_rows and rewrite/include/types/mraceoperator.h. */
#ifndef GT_TYPES_COURSE_H
#define GT_TYPES_COURSE_H

#include "../gt_types.h"
#include "mraceoperator.h"

/* Course group view used by per-car dynamics update (0x00147310). */
typedef struct GtCourseGroupView {
    u8 pad_000[0xe4];
    u8 course_0e4[0x4c];     /* +0x0e4: curve headers and course scalars */
    float grass_130;         /* +0x130: off-track grass friction/drag factor */
    float values_134[0x200]; /* +0x134: mode/surface tables */
} GtCourseGroupView;
_Static_assert(offsetof(GtCourseGroupView, course_0e4) == 0xe4, "GtCourseGroupView course_0e4");
_Static_assert(offsetof(GtCourseGroupView, grass_130) == 0x130, "GtCourseGroupView grass_130");
_Static_assert(offsetof(GtCourseGroupView, values_134) == 0x134, "GtCourseGroupView values_134");

/* Curve basis source/output pair (0x00136854). */
typedef struct GtCourseVec3 {
    float x; /* +0x00 */
    float y; /* +0x04 */
    float z; /* +0x08 */
} GtCourseVec3;
_Static_assert(sizeof(GtCourseVec3) == 0x0c, "GtCourseVec3 size");
_Static_assert(offsetof(GtCourseVec3, z) == 0x08, "GtCourseVec3 z");

#endif /* GT_TYPES_COURSE_H */
