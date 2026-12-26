/* GT PSP EBOOT 0x0023d1a8 - leaf helper */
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

void gen_sg2_b6_0023d1a8(GenObj_sg2_b6_arg0_e6c0eb *value, GenObj_sg2_b6_arg1_d1262c *object2, u32 value3)
{
  GenFrame_0023d1a8 frame;
  s32 state;
  GenObj_sg2_b6_0023d1a8_ptr *entry;
  u8 *handle;
  entry = GT_LOAD_P(GenObj_sg2_b6_0023d1a8_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9b98);
  }
  state = GT_LOAD_FN(GenVfn_0023d1a8_1, GT_LOAD_P(GenVt_0023d1a8_ptr, entry->f_0)->f_3c)(entry);
  if (((-1) < state) && ((handle = (void *) (((u8 *) GT_LOAD_P(void, value->f_14_ptr)) + (state * 4)), state < ((value->f_18 - value->f_14) >> 2))))
  {
    gen_callee_3fccac_0023ce90(frame.f_20, value3);
    if (((void *) handle) != frame.f_20)
    {
      gen_callee_421647_00257ad8(handle, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
