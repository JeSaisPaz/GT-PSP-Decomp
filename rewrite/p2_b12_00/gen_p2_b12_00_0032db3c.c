/* GT PSP EBOOT 0x0032db3c - leaf helper */
#include "p2_b12_00.h"
u32 gen_p2_b12_00_0032db3c(Arg0Object_05060a *object, Arg1Object_b293d0 *object2, u32 value3, u32 value4)
{
  Frame_0032db3c frame;
  s32 state;
  state = GT_LOAD_FN(Vcall_0032db3c_1, GT_LOAD_P(Vtable_0032db3c_object, object->ptr_0)->ptr_64)(object, object2, gt_ptr_from_u32(value3), value4);
  if (state != 0)
  {
    state = GT_LOAD_FN(Vcall_0032db3c_2, GT_LOAD_P(Vtable_0032db3c_object, object->ptr_0)->ptr_10)(object);
    if (state == 0)
    {
      return 0;
    }
    state = sceNetApctlGetInfo_00476f20(8, &frame);
    if (state < 0)
    {
      return 0;
    }
    if (0xf < value3)
    {
      object2->u32_0 = frame.slot_90;
      object2->u32_4 = frame.slot_8c;
      object2->u32_8 = frame.slot_88;
      object2->u32_c = frame.slot_84;
      return 1;
    }
  }
  return 0;
}
