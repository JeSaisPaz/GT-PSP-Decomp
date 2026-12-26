/* GT PSP EBOOT 0x0021c6e8 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_0021c6e8(u32 *object)
{
  GenFrame_0021c6e8 frame;
  u32 result;
  u32 result2;
  s32 state;
  u32 *handle;
  s32 state2;
  result = gen_callee_135f5f_002bf2a4();
  result2 = gen_callee_82bc37_002bf29c();
  gen_callee_671fe3_004153ec(&frame.f_14, result2, 0, frame.f_1f);
  if ((*((s32 *) (GT_LOAD_P(u8, frame.f_14) + (-4)))) < 0)
  {
    result2 = *((u32 *) (GT_LOAD_P(u8, frame.f_14) + (-0xc)));
  }
  else
  {
    gen_callee_960a21_00384ff8(&frame.f_14);
    result2 = *((u32 *) (GT_LOAD_P(u8, frame.f_14) + (-0xc)));
  }
  state = gen_callee_4ef870_002bf554(result, GT_LOAD_P(u8, frame.f_14), result2);
  if (state == 0)
  {
    handle = &frame.f_1c;
    gen_callee_cba0c6_00290cc4(handle, gen_arrs32_004f2ed8);
    if (object != handle)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
  }
  else
  {
    if ((*((s32 *) (GT_LOAD_P(u8, frame.f_14) + (-4)))) < 0)
    {
      result = *((u32 *) (GT_LOAD_P(u8, frame.f_14) + (-0xc)));
    }
    else
    {
      gen_callee_960a21_00384ff8(&frame.f_14);
      result = *((u32 *) (GT_LOAD_P(u8, frame.f_14) + (-0xc)));
    }
    handle = &frame.f_18;
    gen_callee_bf8b5e_002910d0(handle, GT_LOAD_P(u8, frame.f_14), result, 0x10);
    if (object != handle)
    {
      gen_callee_a4acde_00257ad8(object, frame.f_18);
    }
  }
  gen_callee_3403e7_002579ec(handle);
  if (((GT_LOAD_P(u8, frame.f_14) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_14) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_14) + (-0xc), &frame.f_20);
  }
  return;
}
