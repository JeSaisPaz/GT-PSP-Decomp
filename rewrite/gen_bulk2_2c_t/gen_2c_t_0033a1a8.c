/* GT PSP EBOOT 0x0033a1a8 - leaf helper */
#include "gen_bulk2_2c_t.h"

s32 gen_2c_t_0033a1a8(GenObj_2c_t_arg0_a3983c *object, void *value2, s32 value3)
{
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 state;
  if (value3 != 0)
  {
    offset3 = object->f_28;
    offset2 = value3;
    while (1)
    {
      offset = object->f_24 - offset3;
      if (offset < offset2)
      {
        state = offset2 - offset;
      }
      else
      {
        state = 0;
        offset = offset2;
      }
      gen_callee_00375a88(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) GT_LOAD_P(void, object->f_20))))))))))))) + offset3, value2, offset);
      offset2 = object->f_28;
      value2 = value2 + offset;
      object->f_28 = offset + offset2;
      if (((offset + offset2) == object->f_24) && ((offset2 = GT_LOAD_FN(GenVfn_0033a1a8_1, GT_LOAD_P(GenVt_0033a1a8_object, object->f_0)->f_14)(object), offset2 < 0)))
      {
        return offset2;
      }
      if (state == 0)
        break;
      offset3 = object->f_28;
      offset2 = state;
    }

  }
  return value3;
}
