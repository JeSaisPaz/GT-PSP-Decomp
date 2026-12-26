/* GT PSP EBOOT 0x00355c14 - initialise the stream slot table and its fixed records */
#include "r7_stream.h"

void stream_slot_object_init_00355c14(R7StreamSlotObject *object)
{
    s32 i;

    for (i = 0; i != 30; i++) {
        object->slots[i].link_b = (u8)(i + 2);
        object->slots[i].payload = 0;
    }
    object->tail_200.byte_4 = 0xff;
    object->header.word_8 = object->tail_200.copied_c;
    object->tail_200.flag_6 = 1;
    object->tail_200.value_8 = (u16)object->source_210;
    object->tail_f0.payload = 0;
    object->tail_f0.link_b = 0xff;
    object->header.flag = 1;
    object->header.link_a = 0xff;
    object->header.link_b = 0xff;
    object->header.link_c = 0xff;
    object->header.link_d = 0xff;
    object->header.value_6 = (u16)object->source_210;
    object->tail_200.byte_1 = 0;
    object->tail_200.byte_0 = 0;
    object->tail_200.link_b = 0xff;
    object->tail_200.link_a = 0xff;
    object->tail_200.byte_5 = 0xff;
}
