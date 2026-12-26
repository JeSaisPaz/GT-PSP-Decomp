/* GT PSP EBOOT 0x00239494 - leaf helper */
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

void gen_sg2_b6_00239494(u32 *object, s32 value2, GenObj_sg2_b6_arg2_62d88b *object3)
{
  GenFrame_00239494 frame;
  s32 state;
  u32 result;
  GenObj_sg2_b6_00239494_ptr *entry;
  u8 *handle;
  result = 0;
  if (1 < value2)
  {
    entry = GT_LOAD_P(GenObj_sg2_b6_00239494_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a97cc);
    }
    result = GT_LOAD_FN(GenVfn_00239494_1, GT_LOAD_P(GenVt_00239494_ptr, entry->f_0)->f_3c)(entry);
  }
  handle = gen_callee_64bf7d_003456c0(gen_data_00565524, result);
  gen_callee_fedb89_00381eb8(&frame.f_2c, handle, frame.f_2f);
  gen_callee_90caa8_002692d4(frame.f_28, &frame.f_2c);
  if (object != frame.f_28)
  {
    gen_callee_421647_00257ad8(object, frame.f_28[0]);
  }
  gen_callee_3403e7_002579ec(frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), &frame.f_30);
  }
  return;
}
