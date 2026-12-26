/* GT PSP EBOOT 0x00048244 - leaf helper */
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

u32 gen_sg2_b1_00048244(u32 value, GenObj_sg2_b1_arg1_ddbff0 *object2)
{
  GenFrame_00048244 frame;
  GenObj_sg2_b1_00048244_ptr *entry;
  s32 state;
  s32 state2;
  void *handle;
  void *handle2;
  GenFp_00048244_ptr2 word;
  GenObj_sg2_b1_00048244_obj2 *entry2;
  GenVt_00048244_ptr3 *entry3;
  entry2 = GT_LOAD_P(GenObj_sg2_b1_00048244_obj2, object2->f_0);
  if (entry2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00498b80);
  }
  word = GT_LOAD_FN(GenFp_00048244_ptr2, GT_LOAD_P(GenVt_00048244_ptr3, entry2->f_0)->f_9c);
  gen_callee_7fecae_00265b3c(frame.f_48, gen_str_0049904c);
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_d357c2_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_48);
  GT_STORE_P(frame.f_44 , entry);
  gen_callee_062420_00272ab4(frame.f_3c, &frame.f_44);
  gen_callee_00f46b_00265d68(frame.f_48);
  (*word)(&frame.f_38, entry2, frame.f_3c);
  gen_callee_3403e7_002579ec(frame.f_3c);
  if (GT_LOAD_P(GenObj_sg2_b1_00048244_obj2, frame.f_38) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00498b80);
  }
  entry3 = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(GenObj_sg2_b1_00048244_obj2, frame.f_38)))[0]);
  state = GT_LOAD_FN(GenVfn_00048244_2, entry3->f_3c)(GT_LOAD_P(GenObj_sg2_b1_00048244_obj2, frame.f_38));
  state2 = gen_callee_6bad29_000d07e4();
  if (state == state2)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b1_00048244_obj2, object2->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00048244_ptr3, entry2->f_0);
    }
    word = GT_LOAD_FN(GenFp_00048244_ptr2, GT_LOAD_P(GenVt_00048244_ptr3, *((GT_PTR32(void) *) (void *) (entry2)))->f_9c);
    gen_callee_dbfa2e_00265b3c(frame.f_50, gen_arrs8_00499054);
    entry = gen_callee_583cf8_00257c20(0x18, 4);
    gen_callee_d357c2_00272acc(entry);
    GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
    gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_50);
    GT_STORE_P(frame.f_4c , entry);
    gen_callee_062420_00272ab4(frame.f_40, &frame.f_4c);
    gen_callee_00f46b_00265d68(frame.f_50);
    (*word)(&frame.f_34, entry2, frame.f_40);
    gen_callee_3403e7_002579ec(frame.f_40);
    handle = gen_callee_7179f5_00042e50(value);
    if (GT_LOAD_P(GenObj_sg2_b1_00048244_obj1, frame.f_34) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00498b80);
    }
    handle2 = (void *) GT_LOAD_FN(GenVfn_00048244_1, GT_LOAD_P(GenVt_00048244_obj1, ((GenObj_sg2_b1_00048244_obj1 *) GT_LOAD_P(GenObj_sg2_b1_00048244_obj1, frame.f_34))->f_0)->f_dc)(GT_LOAD_P(GenObj_sg2_b1_00048244_obj1, frame.f_34), 0);
    gen_callee_40d62a_000d1588(handle, handle2);
    gen_callee_3403e7_002579ec(&frame.f_34);
  }
  return gen_callee_3403e7_002579ec(&frame.f_38);
}
