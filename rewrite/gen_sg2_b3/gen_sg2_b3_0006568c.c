/* GT PSP EBOOT 0x0006568c - leaf helper */
#include "gen_sg2_b3.h"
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

void gen_sg2_b3_0006568c(GenObj_sg2_b3_arg0_492b69 *value)
{
  GenFrame_0006568c frame;
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  GenObj_sg2_b3_0006568c_ptr *entry;
  u32 *handle4;
  GenObj_sg2_b3_0006568c_ptr3 *entry2;
  handle = gen_callee_ea4440_002f6a04();
  entry2 = (void *) frame.f_50;
  gen_callee_2e3cdd_002f0df4(entry2, handle, 0);
  entry = (void *) frame.f_90;
  do
  {
    handle = (void *) GT_LOAD_P(void, entry2->f_4_ptr);
    handle2 = (void *) GT_LOAD_P(void, entry2->f_8_ptr);
    handle3 = (void *) GT_LOAD_P(void, entry2->f_c_ptr);
    GT_STORE_P(entry->f_0_ptr2 , (void *) GT_LOAD_P(void, entry2->f_0_ptr));
    entry2 = ((void *) entry2) + 0x10;
    handle4 = ((void *) entry) + 0x10;
    GT_STORE_P(entry->f_4 , handle);
    GT_STORE_P(entry->f_8 , handle2);
    GT_STORE_P(entry->f_c , handle3);
    entry = (void *) handle4;
  }
  while (((void *) entry2) != ((u32 *) (((u8 *) frame.f_50) + 48)));
  *handle4 = entry2->f_0;
  gen_callee_42b109_001074fc(((void *) value) + 0x90);
  value->f_170 = 0;
  gen_callee_165a3d_00065514(value);
  if (value->f_1c4 == '\0')
  {
    gen_callee_e2bec1_002ed2d0(gt_ptr_from_u32(value->f_b0), 0, 1, 1);
  }
  gen_callee_ef31d1_0010792c(((void *) value) + 0x90, frame.f_90, 0, 0);
  GT_LOAD_FN(GenVfn_0006568c_1, GT_LOAD_P(GenVt_0006568c_obj1, ((GenObj_sg2_b3_0006568c_obj1 *) GT_LOAD_P(GenObj_sg2_b3_0006568c_ptr, frame.f_90[0]))->f_0)->f_18)(((GenObj_sg2_b3_0006568c_obj1 *) GT_LOAD_P(GenObj_sg2_b3_0006568c_ptr, frame.f_90[0])));
  if (GT_LOAD_P(GenObj_sg2_b3_0006568c_ptr, frame.f_90[1]) != 0)
  {
    GT_LOAD_FN(GenVfn_0006568c_1, GT_LOAD_P(GenVt_0006568c_obj2, ((GenObj_sg2_b3_0006568c_obj2 *) GT_LOAD_P(GenObj_sg2_b3_0006568c_ptr, frame.f_90[1]))->f_0)->f_1c)(((GenObj_sg2_b3_0006568c_obj2 *) GT_LOAD_P(GenObj_sg2_b3_0006568c_ptr, frame.f_90[1])));
  }
  gen_callee_4daa64_00067600();
  return;
}
