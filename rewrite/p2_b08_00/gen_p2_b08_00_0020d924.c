/* GT PSP EBOOT 0x0020d924 - leaf helper */
#include "p2_b08_00.h"
s32 gen_p2_b08_00_0020d924(u32 value, u32 value2, Arg2Object_b496ce *object3)
{
  Frame_0020d924 frame;
  s32 state;
  state = 0;
  if (object3 != 0)
  {
    state = FUN_73c9_001620e8(object3);
    if (state == 0)
    {
      state = GT_LOAD_FN(Vcall_0020d924_1, GT_LOAD_P(Vtable_0020d924_object3, object3->ptr_0)->ptr_1f0)(object3, value2, value);
    }
    else
    {
      state = GT_LOAD_FN(Vcall_0020d924_2, GT_LOAD_P(Vtable_0020d924_object3, object3->ptr_0)->ptr_1f4)(object3, value2, value);
      if (state == 0)
      {
        FUN_00232c3c(frame.slot_30);
        if (frame.slot_30[0] == 0)
        {
          FUN_00257b7c(gen_str_004a58c8);
        }
        FUN_00230da8(frame.slot_30[0], gen_str_004a58d0);
        FUN_4202_002579ec(frame.slot_30);
      }
    }
  }
  return state;
}
