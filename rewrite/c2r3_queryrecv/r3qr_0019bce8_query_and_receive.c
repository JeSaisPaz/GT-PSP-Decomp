/* GT PSP EBOOT 0x0019bce8 - when count is positive, query the key, report a null result, and receive its extra value. */
#include "c2r3_queryrecv.h"

void r3qr_0019bce8_query_and_receive(R3QueryOwner *owner, u32 key, s32 count, u32 extra)
{
    R3QueryResult result;
    R3QueryExtra extra_slot;
    R3QueryObject *object;

    (void)owner;
    if (count <= 0)
        return;
    r3_query_prepare_001a7370(&extra_slot, extra);
    r3_query_lookup_00199d60(&result, key);
    object = GT_LOAD_P(R3QueryObject, result.object_00);
    if (object == 0)
        r3_query_assert_00257b7c(r3_query_class_004a096c);
    r3_query_receive_0019bcc8(object, extra_slot.word_00);
    r3_query_release_002579ec(&result);
    r3_query_release_002579ec(&extra_slot);
}
