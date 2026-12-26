/* GT PSP EBOOT 0x0026db00 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026db00(GenObj_26_b_arg0_438b3d *object, u32 value2)
{
  GenFrame_0026db00 frame;
  frame.f_1d = (u8) value2;
  frame.f_20 = frame.f_1d & 0x7f;
  if (value2 < 0x80)
  {
    GT_LOAD_FN(GenVfn_0026db00_1, GT_LOAD_P(GenVt_0026db00_object, object->f_0)->f_10c)(object, &frame.f_20, 1, gt_ptr_from_u32(value2));
  }
  else
  {
    frame.f_1e = (u8) (value2 >> 8);
    frame.f_20 = (frame.f_1e & 0x3f) | 0x80;
    if (value2 < 0x4000)
    {
      frame.f_1f = frame.f_1d;
      GT_LOAD_FN(GenVfn_0026db00_1, GT_LOAD_P(GenVt_0026db00_object, object->f_0)->f_10c)(object, &frame.f_20, 2, gt_ptr_from_u32(value2));
    }
    else
    {
      frame.f_1f = (u8) (value2 >> 0x10);
      frame.f_20 = (frame.f_1f & 0x1f) | 0xc0;
      if (value2 < 0x200000)
      {
        frame.f_1f = frame.f_1e;
        frame.f_1e = frame.f_1d;
        GT_LOAD_FN(GenVfn_0026db00_1, GT_LOAD_P(GenVt_0026db00_object, object->f_0)->f_10c)(object, &frame.f_20, 3, gt_ptr_from_u32(value2));
      }
      else
      {
        frame.f_20 = (((u8) (value2 >> 0x18)) & 0xf) | 0xe0;
        if (value2 < 0x10000000)
        {
          GT_LOAD_FN(GenVfn_0026db00_1, GT_LOAD_P(GenVt_0026db00_object, object->f_0)->f_10c)(object, &frame.f_20, 4, gt_ptr_from_u32(value2));
        }
      }
    }
  }
  return;
}
