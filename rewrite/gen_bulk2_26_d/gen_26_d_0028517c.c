/* GT PSP EBOOT 0x0028517c - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028517c(GenObj_26_d_arg0_c9e6aa *object, GenObj_26_d_arg1_9eba0d *object2, u32 value3)
{
  u8 word;
  s32 state;
  u32 result;
  GT_LOAD_FN(GenVfn_0028517c_1, GT_LOAD_P(GenVt_0028517c_object, object->f_0)->f_11c)(object, object2, gt_ptr_from_u32(value3));
  result = 0;
  if ((*((s32 *) (GT_LOAD_P(void, object2->f_0) + (-0xc)))) != 0)
  {
    word = (value3 & 2) != 0;
    result = 5;
    if (!word)
    {
      result = 0;
    }
    state = gen_callee_0030899c(((void *) object) + 0x20, GT_LOAD_P(void, object2->f_0), ((value3 & 6) != 0) || word, result);
    result = 0;
    if (state < 0)
    {
      object->f_14 = 2;
    }
    else
    {
      if ((value3 & 6) != 0)
      {
        gen_callee_003085c0(((void *) object) + 0x20, 2, 0, 0);
      }
      object->f_18 = value3;
      object->f_14 = 0;
      gen_callee_003815e0(((void *) object) + 0x1c, object2);
      result = 1;
    }
  }
  return result;
}
