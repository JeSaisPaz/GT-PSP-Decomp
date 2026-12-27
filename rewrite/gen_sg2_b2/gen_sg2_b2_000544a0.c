/* GT PSP EBOOT 0x000544a0 - leaf helper */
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

u32 gen_sg2_b2_000544a0(u32 value, GenObj_sg2_b2_arg1_f85da6 *object2)
{
  GenFrame_000544a0 frame;
  GenObj_sg2_b2_000544a0_ptr *entry;
  s32 state;
  s32 state2;
  void *handle;
  void *handle2;
  GenFp_000544a0_ptr2 word;
  GenObj_sg2_b2_000544a0_obj2 *entry2;
  GenVt_000544a0_ptr3 *entry3;
  entry2 = GT_LOAD_P(GenObj_sg2_b2_000544a0_obj2, object2->f_0);
  if (entry2 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a14c);
  }
  word = GT_LOAD_FN(GenFp_000544a0_ptr2, GT_LOAD_P(GenVt_000544a0_ptr3, entry2->f_0)->f_9c);
  gen_callee_7fecae_00265b3c(frame.f_48, gen_str_0049a55c);
  entry = gen_callee_583cf8_00257c20(0x18, 4);
  gen_callee_d357c2_00272acc(entry);
  GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
  gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_48);
  GT_STORE_P(frame.f_44 , entry);
  gen_callee_062420_00272ab4(frame.f_3c, &frame.f_44);
  gen_callee_00f46b_00265d68(frame.f_48);
  (*word)(&frame.f_38, entry2, frame.f_3c);
  gen_callee_3403e7_002579ec(frame.f_3c);
  if (GT_LOAD_P(GenObj_sg2_b2_000544a0_obj2, frame.f_38) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_0049a14c);
  }
  /* lw v1,(s0): slot 0x3c of the result object's own vtable */
  entry3 = GT_LOAD_P(GenVt_000544a0_ptr3, GT_LOAD_P(GenObj_sg2_b2_000544a0_obj2, frame.f_38)->f_0);
  state = GT_LOAD_FN(GenVfn_000544a0_2, entry3->f_3c)(GT_LOAD_P(GenObj_sg2_b2_000544a0_obj2, frame.f_38));
  state2 = gen_callee_031e70_000a17f4();
  if (state == state2)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b2_000544a0_obj2, object2->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    /* lw v0,(s3) / lw s2,0x9c(v0): slot 0x9c of entry2's own vtable */
    word = GT_LOAD_FN(GenFp_000544a0_ptr2, GT_LOAD_P(GenVt_000544a0_ptr3, entry2->f_0)->f_9c);
    gen_callee_dbfa2e_00265b3c(frame.f_50, gen_arrs8_0049a564);
    entry = gen_callee_583cf8_00257c20(0x18, 4);
    gen_callee_d357c2_00272acc(entry);
    GT_STORE_P(entry->f_0 , gen_tbl_004b2b88);
    gen_callee_e3e06e_0026572c(((void *) entry) + 0x14, frame.f_50);
    GT_STORE_P(frame.f_4c , entry);
    gen_callee_062420_00272ab4(frame.f_40, &frame.f_4c);
    gen_callee_00f46b_00265d68(frame.f_50);
    (*word)(&frame.f_34, entry2, frame.f_40);
    gen_callee_3403e7_002579ec(frame.f_40);
    handle = gen_callee_18f7a7_00050678(value);
    if (GT_LOAD_P(GenObj_sg2_b2_000544a0_obj1, frame.f_34) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049a14c);
    }
    handle2 = (void *) GT_LOAD_FN(GenVfn_000544a0_1, GT_LOAD_P(GenVt_000544a0_obj1, ((GenObj_sg2_b2_000544a0_obj1 *) GT_LOAD_P(GenObj_sg2_b2_000544a0_obj1, frame.f_34))->f_0)->f_dc)(GT_LOAD_P(GenObj_sg2_b2_000544a0_obj1, frame.f_34), 0);
#if !GT_GUEST_LAYOUT
    {
      /* The car of a mod that is not there is read as no car (runtime/mod/tables/garage_park.hpp). */
      u8 without[0x4c0];
      u32 gt_native_garage(u32 op, const void *object, const void *in, u32 in_size, const void *vacant, void *out);
      if (gt_native_garage(3, handle, handle2, 0x4c0, 0, without) != 0)
      {
        handle2 = without;
      }
      gen_callee_92b6b4_000a2de4(handle, handle2);
    }
#else
    gen_callee_92b6b4_000a2de4(handle, handle2);
#endif
    gen_callee_3403e7_002579ec(&frame.f_34);
  }
  return gen_callee_3403e7_002579ec(&frame.f_38);
}
