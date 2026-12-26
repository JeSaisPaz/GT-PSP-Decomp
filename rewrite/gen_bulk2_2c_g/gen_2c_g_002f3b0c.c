/* GT PSP EBOOT 0x002f3b0c - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f3b0c(GenObj_2c_g_arg0_a874bd *object, u32 value2)
{
  GenFrame_002f3b0c frame;
  s32 offset;
  s32 offset2;
  offset = gen_callee_002f2d14(object);
  if (offset == 0)
  {
    GT_STORE_P(frame.f_40 , (void *) gen_func_002f32a4);
    frame.f_3c = 0;
    frame.f_38 = gen_callee_0043bf20(object->f_1c, object->f_1c + (((u32) object->f_16) * 0x20), &frame.f_40);
    offset = object->f_2c;
    frame.f_30 = frame.f_38;
    if (offset != 0)
    {
      frame.f_4c = 0;
      GT_STORE_P(frame.f_50 , (void *) gen_func_002f3398);
      frame.f_48 = gen_callee_0043bfd4(offset, offset + (((u32) object->f_26) * 0xc), &frame.f_50);
      frame.f_30 = frame.f_48;
    }
    if (object->f_14 != 0)
    {
      offset2 = 0;
      offset = 0;
      do
      {
        gen_callee2_002f2d2c(object, object->f_18 + offset, value2);
        offset2 = offset2 + 1;
        offset = offset + 0x98;
      }
      while (offset2 < ((s32) ((u32) object->f_14_u16)));
    }
    gen_callee_002f3030(object, 0xffffffff);
    object->f_0 = 0x74585333;
  }
  return;
}
