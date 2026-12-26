/* GT PSP EBOOT 0x0022c468 - leaf helper */
#include "gen_sg2_b6.h"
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

void fn_str_hbytedata_0022c468(u8 *object, u32 value2, s32 value3, GenObj_sg2_b6_arg3_83a276 *object4)
{
  GenFrame_0022c468 frame;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  GenObj_sg2_b6_0022c468_ptr *entry;
  (void) value2;
  if (1 < value3)
  {
    gen_callee_c63707_00290da0(frame.f_2c, ((void *) object4) + 4);
    result = gen_callee_ee708e_00305a04(GT_LOAD_P(void, gen_ptr_004f2648));
    entry = GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result2 = GT_LOAD_FN(GenVfn_0022c468_1, GT_LOAD_P(GenVt_0022c468_ptr, entry->f_0)->f_3c)(entry);
    entry = GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, frame.f_2c[0]);
    if (GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a87e0);
    }
    result3 = GT_LOAD_FN(GenVfn_0022c468_2, GT_LOAD_P(GenVt_0022c468_ptr, entry->f_0)->f_dc)(entry, 0);
    if (GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, frame.f_2c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a87e0);
    }
    result4 = GT_LOAD_FN(GenVfn_0022c468_1, GT_LOAD_P(GenVt_0022c468_obj1, ((GenObj_sg2_b6_0022c468_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, frame.f_2c[0]))->f_0)->f_d8)(GT_LOAD_P(GenObj_sg2_b6_0022c468_ptr, frame.f_2c[0]));
    result = gen_callee_52444c_0032d000(result, result2, result3, result4);
    gen_callee_7fbf53_00293a6c(&frame.f_30, result);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    gen_callee_3403e7_002579ec(frame.f_2c);
  }
  return;
}
