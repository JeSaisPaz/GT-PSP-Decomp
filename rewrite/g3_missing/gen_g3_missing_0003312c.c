/* GT PSP EBOOT 0x0003312c - leaf helper */
#include "g3_missing.h"
#include "../include/gt_fpu.h"
void gen_g3_missing_0003312c(u32 *object, s32 value2, Arg2Object_688b5c *object3)
{
  Frame_0003312c frame;
  float value_f;
  u32 result;
  s32 state;
  LocalView_g3_missing_0003312c_ptr *object_ptr;
  if (1 < value2)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0003312c_ptr, object3->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
      state = gen_data_00000000;
    }
    else
    {
      state = object_ptr->s32_0;
    }
    GT_LOAD_FN(Vcall_0003312c_1, GT_LOAD_P(Vtable_0003312c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_28, object_ptr);
    value_f = GenBitsF32((u32) FUN_0031ca54(gen_arru8_004debdc, GT_LOAD_P(u8, frame.slot_28), 0xffffffff));
    object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0003312c_ptr, object3->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
    }
    GT_LOAD_FN(Vcall_0003312c_1, GT_LOAD_P(Vtable_0003312c_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_24, object_ptr);
    result = FUN_0031ca54(gen_arru8_004debd4, GT_LOAD_P(u8, frame.slot_24), 0xffffffff);
    value_f = FUN_0010c838(gt_fpu_bits(value_f), result);
    FUN_c667_00283eec(value_f, &frame.slot_2c);
    if (object != (&frame.slot_2c))
    {
      FUN_00257ad8(object, frame.slot_2c);
    }
    FUN_002579ec(&frame.slot_2c);
    if (((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_2f);
    }
    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
    }
  }
  return;
}
