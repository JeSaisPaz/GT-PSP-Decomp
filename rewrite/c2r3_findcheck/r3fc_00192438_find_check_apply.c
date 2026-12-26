/* GT PSP EBOOT 0x00192438 - assign the source slot when its object matches the handle thunk. */
#include "c2r3_findcheck.h"

u32 r3fc_00192438_find_check_apply(R3FindSlot *destination, const R3FindSlot *source)
{
    R3FindObject *object = GT_LOAD_P(R3FindObject, source->object_00);
    if (object != 0) {
        u32 handle = r3_find_handle_00191c78();
        if (r3_find_check_00272f20(object, handle) != 0) {
            r3_find_assign_00257ad8(destination, GT_LOAD_P(R3FindObject, source->object_00));
            return 1u;
        }
    }
    return 0u;
}
