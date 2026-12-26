/* GT PSP EBOOT 0x0032e5e0 - leaf helper */
#include "gen_r6_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r6_sample_0032e5e0(GenObj_r6_sample_arg0_46d71a *object)
{
  s32 state;
  u32 word;
  state = GT_LOAD_FN(GenVfn_0032e5e0_1, GT_LOAD_P(GenVt_0032e5e0_object, object->f_0)->f_60)(object);
  if ((state == 0) && ((state = GT_LOAD_FN(GenVfn_0032e5e0_2, GT_LOAD_P(GenVt_0032e5e0_object, object->f_0)->f_58)(object, 2), state == 0)))
  {
    return 0;
  }
  if (object->f_4 == 1)
  {
    word = 0;
  }
  else
  {
    object->f_4 = 1;
    state = gen_callee_00476ec8();
    word = 1;
    if (state < 0)
    {
      word = 0;
      object->f_4 = 0;
    }
  }
  return word;
}
