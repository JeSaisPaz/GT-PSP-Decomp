/* Shared MProject / Adhoc UI project root layout types (EU UCES01245 v2.00, guest 32-bit layout).
 * Consolidated from verified offsets in rewrite/include/types/adhoc_ui.h and b07_proj_*. */
#ifndef GT_TYPES_MPROJECT_H
#define GT_TYPES_MPROJECT_H

#include "../gt_types.h"
#include "mwidget.h"

/* MProject inherits MComposite/MWidget node header and holds a root widget pointer and render context. */
typedef struct GtMProject {
    GT_PTR32(const void) vtable_00;           /* +0x00 */
    u8 pad_04[0x10];
    GT_PTR32(GtUiRenderContext) render_ctx;   /* +0x14 */
    u8 pad_18[0xc8];
    u32 flags_e0;                    /* +0xe0 */
    u32 pad_e4;                      /* +0xe4 */
    GtUiChildList children;          /* +0xe8 */
    u32 child_count;                 /* +0xf0 */
} GtMProject;
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(GtMProject, render_ctx) == 0x14, "GtMProject render_ctx");
_Static_assert(offsetof(GtMProject, flags_e0) == 0xe0, "GtMProject flags_e0");
_Static_assert(offsetof(GtMProject, children) == 0xe8, "GtMProject children");
_Static_assert(offsetof(GtMProject, child_count) == 0xf0, "GtMProject child_count");
_Static_assert(sizeof(GtMProject) == 0xf4, "GtMProject size");
#endif

#endif /* GT_TYPES_MPROJECT_H */
