/* GT PSP EBOOT 0x00075a18 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00075a18(GenObj_front_06_arg0_9eba0d *object, u32 value2)
{
  GenFrame_00075a18 frame;
  void *handle;
  void *handle2;
  s32 state;
  s32 state2;
  gen_callee_8f6f21_002b45f0(frame.f_2c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_2c);
  if ((0 < frame.f_24) && ((handle2 = gen_callee_171cf2_000716f0(object, 0, handle), handle2 != 0)))
  {
    state = gen_callee_c16517_00066950(handle2, gen_tbl_0049c08c);
    if (state == 0)
    {
      state = gen_callee_c16517_00066950(handle2, gen_tbl_0049c088);
      if (state == 0)
      {
        state = gen_callee_c16517_00066950(handle2, gen_arru8_0049c094);
        if (state == 0)
          goto label_1;
        handle = GT_LOAD_P(void, object->f_0);
      }
      else
      {
        handle = GT_LOAD_P(void, object->f_0);
      }
    }
    else
    {
      handle = GT_LOAD_P(void, object->f_0);
    }
    gen_callee_9fe625_000672e8(handle, handle2);
  }
  label_1:
  if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00571298) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), frame.f_30);
  }

  return;
}
