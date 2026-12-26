/* GT PSP EBOOT 0x0017e330 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017e330(Arg0Object_29439e *value, u32 value2)
{
  Frame_0017e330 frame;
  u32 *aux_ptr;
  if (value->s32_1f8 != 0)
  {
    FUN_00294c1c(&frame.slot_24, 1);
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r2_b05_00_NestedView_0017e330_1, frame.slot_24)->voidptr_14);
    GT_STORE_P(frame.slot_2c , value);
    thunk_FUN_6c6e_00272aac(&frame.slot_28, &frame.slot_2c);
    if (aux_ptr != (&frame.slot_28))
    {
      FUN_00257ad8(aux_ptr, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    FUN_0019897c(frame.slot_30, value2, value, &value->s32_1f8, &frame.slot_24);
    FUN_001a5324(gt_ptr_from_u32(value2), gt_u32_from_ptr(frame.slot_30));
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_24);
  }
  return;
}
