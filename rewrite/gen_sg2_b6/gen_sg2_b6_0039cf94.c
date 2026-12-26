/* GT PSP EBOOT 0x0039cf94 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

s32 gen_sg2_b6_0039cf94(GenObj_sg2_b6_arg0_682b06 *object)
{
  u32 *handle;
  s32 state;
  if (object == 0)
  {
    state = 0;
  }
  else
  {
    if (((void *) GT_LOAD_P(void, object->f_0_ptr)) == 0)
    {
      if ((gen_u8_00571290 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571290), state != 0)))
      {
        gen_data_0057187c = 0;
        handle = gen_arru32_00571878;
        gen_data_00571880 = 0;
        gen_data_00571878 = 0;
        gen_callee_a3228d_00360494(gen_arru8_00571290);
      }
      else
      {
        handle = gen_arru32_00571878;
      }
    }
    else
    {
      handle = (void *) GT_LOAD_FN(GenVfn_0039cf94_1, GT_LOAD_P(GenVt_0039cf94_obj1, ((GenObj_sg2_b6_0039cf94_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr)))->f_0)->f_8)(((GenObj_sg2_b6_0039cf94_obj1 *) ((void *) GT_LOAD_P(void, object->f_0_ptr))));
    }
    if ((gen_u8_00571760 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571760), state != 0)))
    {
      gen_data_0057185c = 0;
      gen_data_00571858 = 0;
      gen_data_00571854 = 0;
      gen_callee_a3228d_00360494(gen_arru8_00571760);
    }
    if (handle == gen_arru32_00571854)
    {
      state = object->f_0 + 4;
    }
    else
    {
      state = 0;
    }
  }
  return state;
}
