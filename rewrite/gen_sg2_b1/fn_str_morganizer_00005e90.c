/* GT PSP EBOOT 0x00005e90 - leaf helper */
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

void fn_str_morganizer_00005e90(u32 value, u32 value2, s32 value3, GenObj_sg2_b1_arg3_0be234 *value4)
{
  GenFrame_00005e90 frame;
  void *handle;
  u32 result;
  GenObj_sg2_b1_00005e90_ptr *entry;
  GenObj_sg2_b1_00005e90_ptr2 *entry2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_4535f3_00005dbc(&frame.f_3c, gt_ptr_from_u32(value2));
    gen_callee_3403e7_002579ec(&frame.f_3c);
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_00005e90_ptr2, frame.f_3c)->f_118_ptr1);
    gen_callee_0a4fd5_000257a8(&frame.f_40, value4);
    if (frame.f_40 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00494248);
    }
    handle = gen_callee_ce3aea_000254d0(frame.f_40);
    gen_callee_5725f3_002579ec(&frame.f_40);
    gen_callee_c0fc57_0005b3ac(handle, 1);
    gen_callee_3d17a4_00165b98(GT_LOAD_P(GenObj_sg2_b1_00005e90_ptr2, frame.f_3c), &frame.f_38, &frame.f_34, &frame.f_30, frame.f_2c);
    gen_callee_6e7444_0005a314(GenDivF(frame.f_38, gen_fdata_004da764), GenDivF(frame.f_34, gen_fdata_004da760), GenDivF(frame.f_30, gen_fdata_004da764), GenDivF(frame.f_2c[0], gen_fdata_004da760), 1.0f, handle);
    result = 0;
    if (1 < value3)
    {
      entry = GT_LOAD_P(GenObj_sg2_b1_00005e90_ptr, value4->f_4);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004941fc);
      }
      result = GT_LOAD_FN(GenVfn_00005e90_1, GT_LOAD_P(GenVt_00005e90_ptr, entry->f_0)->f_3c)(entry);
    }
    GT_STORE_P(entry2->f_0_ptr1 , handle);
    entry2->f_4 = result;
  }
  return;
}
