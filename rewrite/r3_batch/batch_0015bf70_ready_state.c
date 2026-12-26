/* GT PSP EBOOT 0x0015BF70 - ready flag from object fields and the two global flags. */
#include "r3_batch.h"

u32 batch_0015bf70_ready_state(R3ReadyState *object)
{
    u32 ready = 1u;
    if (object->half_30 == 0u) {
        if (r3b_data_004da70d[0] == 0u) {
            ready = 0u;
        } else if (object->byte_32 == 0u) {
            if (r3b_data_004ef650[0] != 0u)
                ready = 0u;
            else if (object->byte_33 == 0u)
                ready = 0u;
        }
    }
    return ready;
}
