/* GT PSP EBOOT 0x0044a6b0 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 r8u_rest19_0044a6b0(GenObj_rest19_arg0_682b06 *object)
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
      handle = (void *) GT_LOAD_FN(GenVfn_0044a6b0_1, GT_LOAD_P(GenVt_0044a6b0_obj1, ((GenObj_rest19_0044a6b0_obj1 *) GT_LOAD_P(void, object->f_0_ptr))->f_0)->f_8)(((GenObj_rest19_0044a6b0_obj1 *) GT_LOAD_P(void, object->f_0_ptr)));
    }
    if ((gen_u8_00573378 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00573378), state != 0)))
    {
      gen_data_00573388 = 0;
      gen_data_00573384 = 0;
      gen_data_00573380 = 0;
      gen_callee_a3228d_00360494(gen_arru8_00573378);
    }
    if (R8U_A(handle) == R8U_A(gen_arru32_00573380))
    {
      state = object->f_0 + 8;
    }
    else
    {
      state = 0;
    }
  }
  return state;
}
