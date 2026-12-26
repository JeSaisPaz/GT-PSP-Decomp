/* GT PSP EBOOT 0x0032de80 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0032de80(Arg0Object_74ba28 *object, s32 value2, Arg2Object_b293d0 *object3, u32 value4)
{
  Frame_0032de80 frame;
  s32 state;
  u32 word;
  state = GT_LOAD_FN(Vcall_0032de80_1, GT_LOAD_P(Vtable_0032de80_object, object->ptr_0)->ptr_64)(object, gt_ptr_from_u32(value2), object3, value4);
  word = 0;
  if (state != 0)
  {
    state = GT_LOAD_FN(Vcall_0032de80_2, GT_LOAD_P(Vtable_0032de80_object, object->ptr_0)->ptr_10)(object);
    if (state == 0)
    {
      word = 0;
    }
    else
    {
      if (value2 == 1)
      {
        state = sceNetApctlGetInfo_00476f20(0xb, &frame);
      }
      else
      {
        if (value2 != 2)
        {
          return 0;
        }
        state = sceNetApctlGetInfo_00476f20(0xc, &frame);
      }
      if (state < 0)
      {
        word = 0;
      }
      else
        if ((value2 == 1) || ((word = 1, value2 == 2)))
      {
        word = 1;
        object3->u32_0 = frame.slot_90;
        object3->u32_4 = frame.slot_8c;
        object3->u32_8 = frame.slot_88;
        object3->u32_c = frame.slot_84;
      }
    }
  }
  return word;
}
