/* GT PSP EBOOT 0x0042ea04 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_0042ea04(u32 value, GenObj_t30_arg1_1940b0 *value2)
{
  GenFrame_0042ea04 frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    gen_t30_0042ea04(value, (void *) GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    handle = ((void *) GT_LOAD_P(void, value2->f_10)) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(((void *) GT_LOAD_P(void, value2->f_10)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(handle, frame.f_30);
    }
    gen_callee_00257c54(value2, 0x18, 4);
    value2 = handle2;
  }

  return;
}
