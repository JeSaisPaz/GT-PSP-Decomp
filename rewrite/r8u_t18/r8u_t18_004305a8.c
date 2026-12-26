/* GT PSP EBOOT 0x004305a8 - leaf helper */
#include "r8u_t18.h"

void r8u_t18_004305a8(u32 value, GenObj_t18_arg1_1940b0 *value2)
{
  GenFrame_004305a8 frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    r8u_t18_004305a8(value, GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    handle = GT_LOAD_P(void, value2->f_10) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(void, value2->f_10) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(handle, frame.f_30);
    }
    gen_callee_00331254(value2, 0x1c, 4);
    value2 = handle2;
  }

  return;
}
