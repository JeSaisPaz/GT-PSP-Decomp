/* GT PSP EBOOT 0x00284c48 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00284c48(GenObj_26_d_arg0_0f43ae *object, s32 value2, u32 value3)
{
  s32 offset;
  s32 offset2;
  u32 offset3;
  offset3 = 0;
  if (value3 != 0)
  {
    offset = object->f_140;
    while (1)
    {
      offset2 = value3 - offset3;
      if (0xfff < ((value3 - offset3) + offset))
      {
        offset2 = 0x1000 - offset;
      }
      gen_callee_00375a88(GT_LOAD_P(void, object->f_138) + offset, value2 + offset3, offset2);
      offset = object->f_140;
      offset3 = offset3 + offset2;
      object->f_140 = offset2 + offset;
      if (0xfff < ((u32) (offset2 + offset)))
      {
        GT_LOAD_FN(GenVfn_00284c48_1, GT_LOAD_P(GenVt_00284c48_object, object->f_0)->f_120)(object);
      }
      if (value3 <= offset3)
        break;
      offset = object->f_140;
    }

  }
  return offset3;
}
