/* GT PSP EBOOT 0x0038e790 - sift an item up a binary min-heap */
#include "r7_script.h"
#include "../include/gt_fpu.h"

void script_heap_sift_up_0038e790(R7ScriptHeapItem *heap, s32 index, s32 floor, const R7ScriptHeapItem *item)
{
    float key;
    float tie;
    R7ScriptHeapItem *slot;
    R7ScriptHeapItem *parent;
    s32 parent_index;

    key = item->key;
    tie = item->tie;
    for (;;) {
        if (index <= floor) {
            slot = heap + index;
            slot->key = key;
            slot->tie = tie;
            return;
        }
        parent_index = (index - 1) / 2;
        parent = heap + parent_index;
        slot = heap + index;
        if (key <= parent->key) {
            if (key < parent->key) {
                slot->key = key;
                slot->tie = tie;
                return;
            }
            if ((s32) gt_fpu_bits(tie) <= (s32) gt_fpu_bits(parent->tie)) {
                slot->key = key;
                slot->tie = tie;
                return;
            }
        }
        slot->tie = parent->tie;
        slot->key = parent->key;
        index = parent_index;
    }
}
