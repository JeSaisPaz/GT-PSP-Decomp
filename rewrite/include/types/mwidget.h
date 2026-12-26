/* Shared MWidget / Adhoc UI widget layout types (EU UCES01245 v2.00, guest 32-bit layout).
 * Consolidated from verified offsets in rewrite/include/types/adhoc_ui.h, r3_leaves, and b05_ui_*. */
#ifndef GT_TYPES_MWIDGET_H
#define GT_TYPES_MWIDGET_H

#include "../gt_types.h"
#include "adhoc_ui.h"

/* Compact widget flag state view (r3_leaves). */
typedef struct GtMWidgetState {
    u8 pad_00[0x14];
    u8 flag_14; /* +0x14 */
    u8 pad_15[0x33];
    u8 flag_48; /* +0x48 */
} GtMWidgetState;
_Static_assert(offsetof(GtMWidgetState, flag_14) == 0x14, "GtMWidgetState flag_14");
_Static_assert(offsetof(GtMWidgetState, flag_48) == 0x48, "GtMWidgetState flag_48");

/* MWidget / MComposite header: flags at +0xe0 (bit 0x1000 = has parent), children at +0xe8/+0xf0. */
typedef struct GtMWidget {
    GT_PTR32(const void) vtable_00;  /* +0x00 */
    u8 pad_04[0xdc];
    u32 flags_e0;           /* +0xe0: bit 0x1000 = walk parent chain (0x00164850) */
    u32 pad_e4;             /* +0xe4 */
    GtUiChildList children; /* +0xe8 */
    u32 child_count;        /* +0xf0 */
} GtMWidget;
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(GtMWidget, flags_e0) == 0xe0, "GtMWidget flags_e0");
_Static_assert(offsetof(GtMWidget, children) == 0xe8, "GtMWidget children");
_Static_assert(offsetof(GtMWidget, child_count) == 0xf0, "GtMWidget child_count");
_Static_assert(sizeof(GtMWidget) == 0xf4, "GtMWidget size");
#endif

#endif /* GT_TYPES_MWIDGET_H */
