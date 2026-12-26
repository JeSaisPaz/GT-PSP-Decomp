/* GT PSP EBOOT 0x0004be7c - leaf helper */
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

void fn_str_mcarparameter_0004be7c(u8 *object, void *object2)
{
  GenFrame_0004be7c frame;
  u32 *handle;
  void *handle2;
  u32 *handle3;
  u32 *handle4;
  u32 word;
  u32 word2;
  GenObj_sg2_b1_0004be7c_ptr4 *entry;
  GenObj_sg2_b1_0004be7c_ptr5 *entry2;
  GenObj_sg2_b1_0004be7c_ptr6 *entry3;
  void *handle5;
  gen_callee_cc26a2_000507c4(frame.f_1c, object2);
  if (frame.f_1c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004993bc);
  }
  handle5 = gen_callee_18f7a7_00050678(frame.f_1c[0]);
  gen_callee_5725f3_002579ec(frame.f_1c);
  handle3 = gen_callee_425086_000a1d0c(handle5);
  handle4 = gen_callee_11d721_003275e0(0x38);
  handle = handle4;
  entry3 = (void *) handle3;
  do
  {
    entry2 = (void *) entry3;
    entry = (void *) handle;
    handle2 = GT_LOAD_P(void, entry2->f_4);
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    entry3 = ((void *) entry2) + 0x10;
    GT_STORE_P(entry->f_4_ptr1 , handle2);
    entry->f_8 = word;
    entry->f_c = word2;
    handle = (void *) (&entry->f_10);
  }
  while (((void *) entry3) != ((u32 *) (((u8 *) handle3) + 48)));
  handle2 = GT_LOAD_P(void, entry3->f_0);
  entry->f_14 = entry2->f_14;
  GT_STORE_P(entry->f_10_ptr1 , handle2);
  gen_callee_f94103_0024eab8(&frame.f_20, gen_data_004ded08, handle4, 0xffffffff, gt_u32_from_ptr((const void *)gen_func_0004b734), 0);
  if (((void *) object) != (&frame.f_20))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_20);
  }
  gen_callee_3403e7_002579ec(&frame.f_20);
  gen_data_004decec = gen_data_004decec + 1;
  return;
}
