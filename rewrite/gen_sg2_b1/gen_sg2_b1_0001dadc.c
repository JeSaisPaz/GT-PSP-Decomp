/* GT PSP EBOOT 0x0001dadc - leaf helper */
#include "gen_sg2_b1.h"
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

u32 gen_sg2_b1_0001dadc(u32 value, u32 value2)
{
  GenFrame_0001dadc frame;
  u32 state;
  s32 state2;
  u32 *handle;
  u32 offset;
  u32 offset2;
  GenVt_0001dadc_tmp2 *entry;
  gen_callee_ec58b1_00268410(&frame.f_34, value);
  if (GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_34) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00495698);
  }
  entry = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_34)))[0]);
  GT_LOAD_FN(GenVfn_0001dadc_1, entry->f_c)(&frame.f_30, GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_34));
  gen_callee_ec58b1_00268410(&frame.f_3c, value2);
  if (GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_3c) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00495698);
  }
  entry = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_3c)))[0]);
  GT_LOAD_FN(GenVfn_0001dadc_1, entry->f_c)(&frame.f_38, GT_LOAD_P(GenObj_sg2_b1_0001dadc_obj1, frame.f_3c));
  offset = *((u32 *) (GT_LOAD_P(u8, frame.f_30) + (-0xc)));
  frame.f_2c = offset;
  offset2 = *((u32 *) (GT_LOAD_P(u8, frame.f_38) + (-0xc)));
  handle = frame.f_28;
  if (offset <= offset2)
  {
    handle = &frame.f_2c;
  }
  frame.f_28[0] = offset2;
  state = gen_callee_644496_00332170(GT_LOAD_P(u8, frame.f_30), GT_LOAD_P(u8, frame.f_38), *handle);
  offset = offset - offset2;
  if (state != 0)
  {
    offset = state;
  }
  if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), frame.f_3f);
  }
  gen_callee_3403e7_002579ec(&frame.f_3c);
  if (((GT_LOAD_P(u8, frame.f_30) + (-0xc)) != gen_arru8_00570fd0) && ((state2 = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_30) + (-4), 0xffffffff), state2 < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_30) + (-0xc), &frame.f_40);
  }
  gen_callee_3403e7_002579ec(&frame.f_34);
  return offset >> 0x1f;
}
