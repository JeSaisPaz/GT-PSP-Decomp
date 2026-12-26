/* GT PSP EBOOT 0x0000b2c8 - leaf helper */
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

void fn_str_mracedisplayface_0000b2c8(u32 value, u32 value2, s32 value3, GenObj_sg2_b1_arg3_dd1e53 *object4)
{
  GenFrame_0000b2c8 frame;
  u32 result;
  GenObj_sg2_b1_0000b2c8_ptr *entry;
  GenObj_sg2_b1_0000b2c8_tmp2 *entry2;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_812ab0_0000b0c0(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_sg2_b1_0000b2c8_tmp2, frame.f_20[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946f4);
    }
    entry = GT_LOAD_P(GenObj_sg2_b1_0000b2c8_ptr, object4->f_0);
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_0000b2c8_tmp2, frame.f_20[0])->f_e8_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946dc);
    }
    result = GT_LOAD_FN(GenVfn_0000b2c8_1, GT_LOAD_P(GenVt_0000b2c8_ptr, entry->f_0)->f_3c)(entry);
    entry2 = GT_LOAD_P(GenObj_sg2_b1_0000b2c8_tmp2, entry2->f_4);
    if (entry2 != 0)
    {
      gen_callee_f1ccf5_0008f638(entry2, result);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
