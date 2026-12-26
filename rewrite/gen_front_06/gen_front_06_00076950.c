/* GT PSP EBOOT 0x00076950 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076950(u32 *object, u32 value2)
{
  GenFrame_00076950 frame;
  void *handle;
  s32 state;
  u32 *handle2;
  gen_callee_8f6f21_002b45f0(frame.f_28, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_28);
  if (frame.f_20 < 1)
  {
    handle2 = (void *) (GT_LOAD_P(u8, frame.f_28[0]) + (-0xc));
    if (handle2 == gen_arru32_00571298)
    {
      return;
    }
  }
  else
  {
    state = gen_callee_418ad0_000716f0(object, gen_tbl_0049c070, gen_str_0049c074);
    if (state != 0)
    {
      gen_callee_b79965_00068798(&frame.f_2c, *object, handle);
      gen_callee_f8b589_0006ab48(gt_ptr_from_u32(state), GT_LOAD_P(u8, frame.f_2c), 0);
      if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_2f);
      }
    }
    handle2 = (void *) (GT_LOAD_P(u8, frame.f_28[0]) + (-0xc));
    if (handle2 == gen_arru32_00571298)
    {
      return;
    }
  }
  state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff);
  if (state < 1)
  {
    gen_callee_42d816_0038f554(handle2, &frame.f_30);
  }
  return;
}
