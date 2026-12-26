/* GT PSP EBOOT 0x00391120 - leaf helper */
#include "gen_bulk2_38_a.h"

void gen_38_a_00391120(u32 value, GenObj_38_a_arg1_3851fa *value2)
{
  GenFrame_00391120 frame;
  s32 state;
  u32 *handle;
  void *handle2;
  while (value2 != 0)
  {
    gen_38_a_00391120(value, GT_LOAD_P(void, value2->f_c));
    handle2 = GT_LOAD_P(void, value2->f_8);
    handle = (void *)((u8 *) GT_LOAD_P(void, value2->f_14) - 0xc);
    if (handle != gen_arru32_00571298)
    {
      state = gen_callee3_0035c804(GT_LOAD_P(void, value2->f_14) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_0038f554(handle, frame.f_2f);
      }
    }
    handle = GT_LOAD_P(void, value2->f_10) + (-0xc);
    if ((handle != gen_arru32_00571298) && ((state = gen_callee3_0035c804(GT_LOAD_P(void, value2->f_10) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_0038f554(handle, &frame.f_30);
    }
    gen_callee2_00331254(value2);
    value2 = handle2;
  }

  return;
}
