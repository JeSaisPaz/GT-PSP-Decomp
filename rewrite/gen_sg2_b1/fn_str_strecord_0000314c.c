/* GT PSP EBOOT 0x0000314c - leaf helper */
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

void fn_str_strecord_0000314c(u32 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_9db9e8 *object4)
{
  GenFrame_0000314c frame;
  s32 state;
  GenObj_sg2_b1_0000314c_ptr *entry;
  GenObj_sg2_b1_0000314c_ptr2 *entry2;
  GenFp_0000314c_ptr3 word2;
  u64 result;
  GenVt_0000314c_tmp2 *entry3;
  if (0 < value3)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b1_0000314c_ptr2, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00493da8);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(GenVfn_0000314c_2, GT_LOAD_P(GenVt_0000314c_ptr2, entry2->f_0)->f_50)(entry2);
    state = gen_callee_d9b98e_0012c204((s32) result, (s32) (((u64) result) >> 0x20));
    if (((-1) < state) && (state < 0x5a))
    {
      gen_callee_33d091_00253854(&frame.f_44, value2);
      if (GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_44) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493dd8);
      }
      entry3 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_44)))[0]);
      word2 = GT_LOAD_FN(GenFp_0000314c_ptr3, entry3->f_9c);
      gen_callee_7fecae_00265b3c(frame.f_50, gen_str_00493e54);
      entry = gen_callee_583cf8_00257c20(0x18, 4);
      gen_callee_d357c2_00272acc(entry);
      GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
      gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_50);
      GT_STORE_P(frame.f_4c , entry);
      gen_callee_062420_00272ab4(frame.f_48, &frame.f_4c);
      gen_callee_00f46b_00265d68(frame.f_50);
      (*word2)(&frame.f_40, GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_44), frame.f_48);
      if (GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_40) == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00493da8);
      }
      entry3 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_40)))[0]);
      GT_LOAD_FN(GenVfn_0000314c_1, entry3->f_84)(frame.f_3c, GT_LOAD_P(GenObj_sg2_b1_0000314c_obj1, frame.f_40), state);
      if (object != frame.f_3c)
      {
        gen_callee_421647_00257ad8(object, frame.f_3c[0]);
      }
      gen_callee_3403e7_002579ec(frame.f_3c);
      gen_callee_3403e7_002579ec(&frame.f_40);
      gen_callee_3403e7_002579ec(frame.f_48);
      gen_callee_3403e7_002579ec(&frame.f_44);
    }
  }
  return;
}
