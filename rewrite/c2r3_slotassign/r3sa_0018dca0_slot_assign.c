/* GT PSP EBOOT 0x0018dca0 - assign the input slot when it matches the type, else a fresh value. */
#include "c2r3_slotassign.h"

u32 r3sa_0018dca0_slot_assign(R3SmartSlot *output, const R3SmartSlot *input)
{
    R3HolderTempSlot temp;
    R3SlotObject *object = GT_LOAD_P(R3SlotObject, input->object_00);
    R3SlotObject *assigned = 0;
    u32 moved;

    if (object != 0) {
        u32 handle = r3_slot_handle_0018dad8();
        if (r3_slot_check_00272f20(object, handle) == 0) {
            r3_slot_temp_init_00272aa0(&temp);
            moved = GT_LOAD_P(R3SlotObject, temp.value_00) != 0 ? 1u : 0u;
            if (GT_LOAD_P(R3SlotObject, temp.value_00) != 0)
                r3_slot_assign_00257ad8(output, GT_LOAD_P(R3SlotObject, temp.value_00));
            r3_slot_temp_release_002579ec(&temp);
            return moved;
        }
        assigned = GT_LOAD_P(R3SlotObject, input->object_00);
    }
    r3_slot_assign_00257ad8(output, assigned);
    return 1u;
}
