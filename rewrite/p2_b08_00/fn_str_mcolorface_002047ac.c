/* GT PSP EBOOT 0x002047ac - leaf helper */
#include "p2_b08_00.h"
void fn_str_mcolorface_002047ac(u32 value, u32 value2, s32 value3, Arg3Object_17f85f *value4)
{
  Frame_002047ac frame;
  s32 word;
  LocalView_p2_b08_00_002047ac_ptr *object_ptr;
  u32 result;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_00204228(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_6c6e_001ffe58(frame.slot_2c, value4);
    result = 0xffffffff;
    if (1 < value3)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_002047ac_ptr, value4->ptr_4);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a50b8);
        word = 0;
      }
      else
      {
        (void) word;
      }
      result = GT_LOAD_FN(Vcall_002047ac_1, GT_LOAD_P(Vtable_002047ac_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    }
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a50c0);
    }
    if (frame.slot_2c[0] == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a50f8, 0x20);
    }
    FUN_002046b0(frame.slot_30, frame.slot_2c[0] + 0x20, result);
    FUN_4202_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
