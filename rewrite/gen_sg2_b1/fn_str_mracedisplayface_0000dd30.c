/* GT PSP EBOOT 0x0000dd30 - leaf helper */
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

void fn_str_mracedisplayface_0000dd30(u32 value, u32 value2, s32 value3, GenObj_sg2_b1_arg3_9149a3 *object4)
{
  GenFrame_0000dd30 frame;
  s32 state;
  s32 state2;
  GenObj_sg2_b1_0000dd30_ptr *entry;
  GenObj_sg2_b1_0000dd30_tmp3 *entry2;
  (void) value;
  (void) value2;
  if (1 < value3)
  {
    gen_callee_b97345_0000b0c0(gt_u32_from_ptr(frame.f_30), value2);
    if (GT_LOAD_P(GenObj_sg2_b1_0000dd30_tmp3, frame.f_30[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946f4);
      entry = GT_LOAD_P(GenObj_sg2_b1_0000dd30_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_b1_0000dd30_ptr, object4->f_0);
    }
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b1_0000dd30_tmp3, frame.f_30[0])->f_e8_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946dc);
    }
    state = GT_LOAD_FN(GenVfn_0000dd30_1, GT_LOAD_P(GenVt_0000dd30_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_sg2_b1_0000dd30_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946dc);
    }
    state2 = GT_LOAD_FN(GenVfn_0000dd30_1, GT_LOAD_P(GenVt_0000dd30_ptr, entry->f_0)->f_3c)(entry);
    if (state != 0)
    {
      gen_callee_af5acd_0000d684(entry2, entry2->f_54, state, entry2->f_23c_u32, entry2->f_23c_u32, 0);
    }
    if (state2 != 0)
    {
      gen_callee_af5acd_0000d684(entry2, entry2->f_58, state2, entry2->f_23c + 0x40, entry2->f_23c + 0x60, 1);
    }
    gen_callee_3403e7_002579ec(frame.f_30);
  }
  return;
}
