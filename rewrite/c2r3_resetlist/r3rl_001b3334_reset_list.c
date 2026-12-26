/* GT PSP EBOOT 0x001b3334 - clear the guarded static's list and restore its anchor fields. */
#include "c2r3_resetlist.h"
R3ListAnchor *r3rl_001b3334_reset_list(void)
{
    R3ResetList *list = static_list_003fa51c();
    list_clear_003e5b60(list, GT_LOAD_P(R3ListNode, list->head_08));
    GT_STORE_P(list->cursor_10 , &list->anchor_04);
    list->count_14 = 0u;
    GT_STORE_P(list->tail_0c , &list->anchor_04);
    GT_STORE_P(list->head_08 , 0);
    return &list->anchor_04;
}
