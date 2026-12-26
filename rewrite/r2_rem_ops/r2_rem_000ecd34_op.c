/* GT PSP EBOOT 0x000ecd34 - leaf helper */
#include "r2_rem_ops.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r2_rem_000ecd34_op(GenObj_rem_arg0_f02d09 *object)
{
  GenFrame_000ecd34 frame;
  u8 word;
  void *handle;
  GenObj_rem_000ecd34_ptr *entry;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  s32 loop_i;
  GT_STORE_P(object->f_0 , gen_tbl_004bfa50);
  object->f_1c = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_4 = 0;
  object->f_20 = 0;
  loop_i = 2;
  do
  {
    word = loop_i != (-1);
    loop_i = loop_i - 1;
  }
  while (word);
  gen_callee_a04a4c_000abaf0(((void *) object) + 0xbc);
  object->f_c8 = 8;
  object->f_c4 = 0;
  object->f_cb = 0;
  entry = gen_callee_0c0786_0035e344(0x10);
  entry->f_0 = 0;
  entry->f_4 = 1;
  handle2 = gen_callee_7e7948_0036061c(0x54);
  gen_callee_1b6da8_000ed310(handle2);
  GT_STORE_P(entry->f_0_ptr2 , (void *) handle2);
  entry->f_c = 1;
  entry->f_8 = 0;
  handle3 = gen_callee_7e7948_0036061c(8);
  gen_callee_65ef9a_000ecef4(handle3);
  GT_STORE_P(entry->f_8_ptr2 , (void *) handle3);
  GT_STORE_P(object->f_cc_ptr1 , entry);
  if ((gen_data_00571ff8 == '\0') && ((handle5 = gen_callee_156196_0036041c(gen_arrs8_00571ff8), handle5 != 0)))
  {
    GT_STORE_P(gen_ptr_00572000 , gen_data_004bfb00);
    gen_callee_a3228d_00360494(gen_arru8_00571ff8);
  }
  GT_STORE_P(object->f_d0_ptr , &gen_ptr_00572000);
  object->f_d8 = 1;
  object->f_d4 = 0;
  handle4 = gen_callee_7e7948_0036061c(1);
  GT_STORE_P(object->f_d4_ptr2 , (void *) handle4);
  object->f_dc = 0;
  object->f_e0 = 1;
  handle5 = gen_callee_7e7948_0036061c(2);
  object->f_e8 = 0;
  object->f_c9 = 0;
  object->f_ca = 0;
  GT_STORE_P(object->f_dc_ptr2 , (void *) handle5);
  frame.f_30[0] = 0xffffffff;
  gen_callee_9c04fa_003b4760(handle5, ((void *)(((u8 *)(handle5)) + ((object->f_e0 * 2)))), frame.f_30);
  object->f_e4 = object->f_dc;
  return;
}
