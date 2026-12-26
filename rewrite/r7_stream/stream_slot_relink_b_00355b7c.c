/* GT PSP EBOOT 0x00355b7c - relink a slot through the second ring head byte */
#include "r7_stream.h"

void stream_slot_relink_b_00355b7c(R7StreamSlot *slots, R7StreamLinkPair *links, u8 payload, s32 index)
{
    u8 old_head;
    u8 new_index;

    old_head = links->head_b;
    new_index = (u8)index;
    if (old_head == 0xffu) {
        links->head_a = new_index;
    } else {
        slots[old_head].link_b = new_index;
    }
    slots[index].link_b = 0xffu;
    slots[index].payload = payload;
    slots[index].link_a = old_head;
    links->head_b = new_index;
}
