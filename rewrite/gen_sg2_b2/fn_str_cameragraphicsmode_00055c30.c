/* GT PSP EBOOT 0x00055c30 - leaf helper */
#include "gen_sg2_b2.h"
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

void fn_str_cameragraphicsmode_00055c30(s32 *object)
{
  GenFrame_00055c30 frame;
  GT_PTR32(u8) *handle;
  void *handle2;
  u8 *handle3;
  s32 state;
  GT_PTR32(u8) *handle4;
  gen_callee_7fecae_00265b3c(frame.f_40, gen_str_0049ac70);
  handle2 = gen_callee_583cf8_00257c20(0x38, 4);
  gen_callee_afb6bf_0027a914(handle2, frame.f_40);
  GT_STORE_P(frame.f_3c , handle2);
  gen_callee_e7f6ce_00272ab4(&frame.f_34, &frame.f_3c);
  gen_callee_00f46b_00265d68(frame.f_40);
  handle4 = gen_tbl_004d8a28;
  do
  {
    state = frame.f_34;
    if (frame.f_34 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049ac84);
    }
    handle3 = GT_LOAD_P(u8, *handle4);
    handle = (GT_PTR32(u8) *) (((u8 *) handle4) + 4);
    handle4 = (GT_PTR32(u8) *) (((u8 *) handle4) + 8);
    gen_callee_6e05c0_00281b1c(frame.f_38, GT_LOAD_P(u8, *handle));
    gen_callee_a29949_00382e98(state, handle3, frame.f_38);
    gen_callee_3403e7_002579ec(frame.f_38);
  }
  while (handle4 != gen_tbl_004d8a48);
  state = *object;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049ac84);
  }
  gen_callee_d8a189_00278e50(state, &frame.f_34);
  gen_callee_5725f3_002579ec(&frame.f_34);
  return;
}
