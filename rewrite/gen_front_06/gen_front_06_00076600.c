/* GT PSP EBOOT 0x00076600 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00076600(u32 *object, u32 value2)
{
  GenFrame_00076600 frame;
  void *handle;
  s8 *handle2;
  s32 state;
  gen_callee_8f6f21_002b45f0(frame.f_28, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_28);
  handle2 = gen_callee_638d9f_002b456c(frame.f_28);
  if ((handle2 != 0) && ((*handle2) == '\0'))
  {
    handle2 = 0;
  }
  state = gen_callee_d54b6a_000716f0(object, gen_tbl_0049c088, handle2);
  if (state != 0)
  {
    gen_callee_b79965_00068798(&frame.f_2c, *object, handle);
    gen_callee_6f8bc1_0007ae68(gt_ptr_from_u32(state), GT_LOAD_P(u8, frame.f_2c), 0);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_2f);
    }
  }
  if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), &frame.f_30);
  }
  return;
}
