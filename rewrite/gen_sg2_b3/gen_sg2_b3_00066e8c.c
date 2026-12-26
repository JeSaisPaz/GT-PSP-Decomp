/* GT PSP EBOOT 0x00066e8c - leaf helper */
#include "gen_sg2_b3.h"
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

u32 gen_sg2_b3_00066e8c(GenObj_sg2_b3_arg0_ea229c *object, void *value2)
{
  void *handle;
  s32 state;
  if (value2 != 0)
  {
    handle = (void *) GT_LOAD_FN(GenVfn_00066e8c_1, GT_LOAD_P(GenVt_00066e8c_object, object->f_0)->f_c)(object, value2);
    state = gen_callee_02250e_003778c4(handle, value2);
    if (state != 0)
    {
      return 0;
    }
  }
  return 1;
}
