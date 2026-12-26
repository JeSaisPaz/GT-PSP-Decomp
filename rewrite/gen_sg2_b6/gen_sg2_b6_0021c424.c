/* GT PSP EBOOT 0x0021c424 - leaf helper */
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

u32 gen_sg2_b6_0021c424(u8 *object, u32 value2, void *value3)
{
  GenFrame_0021c424 frame;
  GenObj_sg2_b6_0021c424_ptr *entry;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  (void) value2;
  result = gen_callee_135f5f_002bf2a4();
  gen_callee_42f86d_00272abc(frame.f_2c, value3);
  entry = GT_LOAD_P(GenObj_sg2_b6_0021c424_ptr, frame.f_2c[0]);
  if (GT_LOAD_P(GenObj_sg2_b6_0021c424_ptr, frame.f_2c[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66b4);
  }
  result2 = GT_LOAD_FN(GenVfn_0021c424_2, GT_LOAD_P(GenVt_0021c424_ptr, entry->f_0)->f_dc)(entry, 0);
  if (GT_LOAD_P(GenObj_sg2_b6_0021c424_ptr, frame.f_2c[0]) == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66b4);
  }
  result3 = GT_LOAD_FN(GenVfn_0021c424_1, GT_LOAD_P(GenVt_0021c424_obj1, ((GenObj_sg2_b6_0021c424_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0021c424_ptr, frame.f_2c[0]))->f_0)->f_d8)(GT_LOAD_P(GenObj_sg2_b6_0021c424_ptr, frame.f_2c[0]));
  result4 = gen_callee_c7204c_002c016c(result, result2, result3);
  gen_callee_7fbf53_00293a6c(&frame.f_30, result4);
  if (((void *) object) != (&frame.f_30))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_30);
  }
  gen_callee_3403e7_002579ec(&frame.f_30);
  return gen_callee_3403e7_002579ec(frame.f_2c);
}
