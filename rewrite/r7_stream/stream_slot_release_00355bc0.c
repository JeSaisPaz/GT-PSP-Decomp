/* GT PSP EBOOT 0x00355bc0 - remove a slot from both ring link chains */
#include "r7_stream.h"

void stream_slot_release_00355bc0(R7StreamSlot *slots, R7StreamLinkPair *links, s32 index)
{
    R7StreamSlot *slot;
    u8 first;
    u8 second;

    slot = slots + index;
    first = slot->link_a;
    second = slot->link_b;
    if (first == 0xffu)
        links->head_a = second;
    else
        slots[first].link_b = second;
    if (second == 0xffu)
        links->head_b = first;
    else
        slots[second].link_a = first;
    slot->payload = 0;
}
