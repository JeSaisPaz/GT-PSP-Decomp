/* GT PSP EBOOT 0x000743d4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000743d4(u32 *object, u32 value2)
{
  GenFrame_000743d4 frame;
  void *handle;
  s32 state;
  void *handle2;
  s32 state2;
  u32 result;
  s32 offset;
  u64 result2;
  u32 result3;
  s32 state3;
  gen_callee_8f6f21_002b45f0(frame.f_4c, value2);
  handle = gen_callee_638d9f_002b456c(frame.f_4c);
  result2 = gen_callee_58fe79_00373bf4(handle);
  result3 = gt_fpu_bits(gen_callee_0d9def_0036dec8((s32) result2, (s32) (((u64) result2) >> 0x20)));
  if ((0 < frame.f_44) && ((state = gen_callee_8658e3_000672e0(*object), 0 < state)))
  {
    result = *object;
    offset = 0;
    while (1)
    {
      handle2 = gen_callee_311447_00067c5c(result, offset);
      if ((handle2 != 0) && ((state2 = gen_callee_c16517_00066950(handle2, gen_tbl_0049c088), state2 != 0)))
      {
        result = gen_callee_6fce6e_000669a0(handle2, 2);
        gen_callee_409efe_0007dd04(gt_fpu_from_bits(result3), result);
      }
      if (state == (offset + 1))
        break;
      result = *object;
      offset = offset + 1;
    }

  }
  if (((GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc)) != gen_arru8_00571298) && ((state3 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_4c[0]) + (-4), 0xffffffff), state3 < 1)))
  {
    gen_callee_42d816_0038f554(GT_LOAD_P(u8, frame.f_4c[0]) + (-0xc), frame.f_50);
  }
  return;
}
