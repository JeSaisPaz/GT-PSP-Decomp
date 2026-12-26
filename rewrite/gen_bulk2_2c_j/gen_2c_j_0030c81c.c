/* GT PSP EBOOT 0x0030c81c - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_0030c81c(GenObj_2c_j_arg0_491fc9 *object)
{
  s8 state;
  s32 state2;
  do
  {
    if (((s8) object->f_9c) != '\0')
    {
      return;
    }
    gen_callee_00324c44(((void *) object) + 0x64);
    if (object->f_50 == 0)
    {
      state2 = object->f_5c;
    }
    else
    {
      state = (s8) object->f_9c;
      while (1)
      {
        if (state != '\0')
        {
          return;
        }
        GT_LOAD_FN(GenVfn_0030c81c_1, GT_LOAD_P(GenVt_0030c81c_object, object->f_0)->f_40)(object);
        if (object->f_50 == 0)
          break;
        state = (s8) object->f_9c;
      }

      state2 = object->f_5c;
    }
    while (state2 != 0)
    {
      if (((s8) object->f_9c) != '\0')
      {
        return;
      }
      GT_LOAD_FN(GenVfn_0030c81c_1, GT_LOAD_P(GenVt_0030c81c_object, object->f_0)->f_68)(object);
      state2 = object->f_5c;
    }

  }
  while (1);
}
