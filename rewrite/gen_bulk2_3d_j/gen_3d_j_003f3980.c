/* GT PSP EBOOT 0x003f3980 - leaf helper */
#include "gen_bulk2_3d_j.h"

void gen_3d_j_003f3980(u32 value, GenObj_3d_j_arg1_1940b0 *value2)
{
  GenFrame_003f3980 frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    gen_3d_j_003f3980(value, GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    gen_callee_002579ec(((void *) value2) + 0x14);
    handle = ((void *) GT_LOAD_P(void, value2->f_10)) + (-0xc);
    if ((handle != gen_arru32_00570fd0) && ((state = gen_callee2_0035c804(((void *) GT_LOAD_P(void, value2->f_10)) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038142c(handle, frame.f_30);
    }
    gen_callee_00257c54(value2, 0x18, 4);
    value2 = handle2;
  }

  return;
}
