/* Adhoc UI object layouts (guest 32-bit fields read by the readable UI natives).
 * Owner: Adhoc. Pointer-containing structs assert only on the 32-bit guest layout. */
#ifndef GT_TYPES_ADHOC_UI_H
#define GT_TYPES_ADHOC_UI_H

#include "../gt_types.h"

/* MRenderContext: +0x14 holds the render context's update context object. */
typedef struct GtUiRenderContext {
    u8 pad_00[0x14];
    GT_PTR32(void) update_context; /* +0x14 */
} GtUiRenderContext;
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(GtUiRenderContext, update_context) == 0x14, "GtUiRenderContext update_context");
_Static_assert(sizeof(GtUiRenderContext) == 0x18, "GtUiRenderContext size");
#endif

/* MComposite child list (+0xE8, 8-byte engine list head) and child count (+0xF0). */
typedef struct GtUiChildList {
    u32 words[2]; /* +0x00..+0x07 */
} GtUiChildList;

typedef struct GtUiComposite {
    u8 pad_00[0xE8];
    GtUiChildList children; /* +0xE8 */
    u32 child_count;        /* +0xF0 */
} GtUiComposite;
_Static_assert(offsetof(GtUiComposite, children) == 0xE8, "GtUiComposite children");
_Static_assert(offsetof(GtUiComposite, child_count) == 0xF0, "GtUiComposite child_count");
_Static_assert(sizeof(GtUiComposite) == 0xF4, "GtUiComposite size");

#endif /* GT_TYPES_ADHOC_UI_H */
