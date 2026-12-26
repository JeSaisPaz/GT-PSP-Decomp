/* GT PSP EBOOT 0x0000b470 - leaf helper */
#include "gen_sg2_c1.h"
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

u32 fn_str_mracedisplayface_0000b470(u32 *object, u32 value2, s32 value3, GenObj_sg2_c1_arg3_2e5dfc *object4)
{
  GenFrame_0000b470 frame;
  GenObj_sg2_c1_0000b470_ptr *entry;
  GenObj_sg2_c1_0000b470_tmp *entry2;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    gen_callee_5cc42a_0000b0c0(&frame.f_20, value2);
    if (GT_LOAD_P(GenObj_sg2_c1_0000b470_tmp, frame.f_20) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946f4);
      entry2 = (GenObj_sg2_c1_0000b470_tmp *) 0x24590000;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_0000b470_tmp, frame.f_20)->f_e8_ptr1);
    }
    gen_callee_3d8a37_00283eec(&frame.f_1c, GenBitsF32(entry2->f_2d4));
    if (object != (&frame.f_1c))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_1c);
    }
    gen_callee_3403e7_002579ec(&frame.f_1c);
    return gen_callee_3403e7_002579ec(&frame.f_20);
  }
  else
  {
    gen_callee_5cc42a_0000b0c0(frame.f_18, value2);
    if (GT_LOAD_P(GenObj_sg2_c1_0000b470_tmp, frame.f_18[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946f4);
      entry = GT_LOAD_P(GenObj_sg2_c1_0000b470_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_sg2_c1_0000b470_ptr, object4->f_0);
    }
    entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_0000b470_tmp, frame.f_18[0])->f_e8_ptr1);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004946dc);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0000b470_1, GT_LOAD_P(GenVt_0000b470_ptr, entry->f_0)->f_54)(entry));
    entry2->f_2d4 = result;
    return gen_callee_3403e7_002579ec(frame.f_18);
  }
}
