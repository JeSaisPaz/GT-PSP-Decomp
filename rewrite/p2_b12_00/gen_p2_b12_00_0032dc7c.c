/* GT PSP EBOOT 0x0032dc7c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032dc7c(Arg0Object_6d10d6 *object, Arg1Object_b293d0 *object2, u32 value3, u32 value4)
{
  Frame_0032dc7c frame;
  s32 state;
  u32 word;
  state = GT_LOAD_FN(Vcall_0032dc7c_1, GT_LOAD_P(Vtable_0032dc7c_object, object->ptr_0)->ptr_64)(object, object2, gt_ptr_from_u32(value3), value4);
  if (state == 0)
  {
    word = 0;
  }
  else
  {
    state = GT_LOAD_FN(Vcall_0032dc7c_2, GT_LOAD_P(Vtable_0032dc7c_object, object->ptr_0)->ptr_10)(object);
    word = 0;
    if (state != 0)
    {
      state = sceNetApctlGetInfo_00476f20(9, &frame);
      word = 1;
      if (state < 0)
      {
        word = 0;
      }
      else
      {
        object2->u32_0 = frame.slot_90;
        object2->u32_4 = frame.slot_8c;
        object2->u32_8 = frame.slot_88;
        object2->u32_c = frame.slot_84;
      }
    }
  }
  return word;
}
