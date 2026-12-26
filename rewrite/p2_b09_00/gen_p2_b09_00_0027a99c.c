/* GT PSP EBOOT 0x0027a99c - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0027a99c(u32 value, Arg1Object_27d119 *object2, s32 *object3, s32 *object4)
{
  Frame_0027a99c frame;
  u32 *aux_ptr;
  s32 state;
  if ((*object3) == gen_data_004f2fa0)
  {
    state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0027a99c_object2, object2->ptr_0);
    frame.slot_2c = 0;
    frame.slot_3c = 0;
    frame.slot_38 = 0;
    GT_STORE_P(frame.slot_34 , &frame.slot_3c);
    GT_STORE_P(frame.slot_30 , &frame.slot_3c);
    if (state == 0)
    {
      FUN_00257b7c(gen_str_004ad360);
    }
    FUN_3d38_002791f8(state, &frame.slot_40);
    for (aux_ptr = GT_LOAD_P(u32, frame.slot_34); aux_ptr != (&frame.slot_3c); aux_ptr = FUN_0035b100(aux_ptr))
    {
      FUN_0027a360(value, (u32 *) (((u8 *) aux_ptr) + 16), (u32 *) (((u8 *) aux_ptr) + 20));
    }

    FUN_003fc860(&frame.slot_40, frame.slot_38);
  }
  else
  {
    FUN_00259438(&frame.slot_40);
    object2 = GT_LOAD_P(void, object2->voidptr_0);
    if (object2 == 0)
    {
      FUN_00257b7c(gen_str_004ad360);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0027a99c_object2, object2->ptr_0);
    }
    GT_LOAD_FN(Vcall_0027a99c_1, GT_LOAD_P(Vtable_0027a99c_object2, object2->ptr_0)->ptr_10c)(object2, &frame.slot_40, object3);
    if (frame.slot_40 != 0)
    {
      if ((*object4) == gen_data_004f2fdc)
      {
        object4 = object3;
      }
      FUN_ab61_0027a360(value, object4, &frame.slot_40);
    }
    FUN_4202_002579ec(&frame.slot_40);
  }
  return;
}
