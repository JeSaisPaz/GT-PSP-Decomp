/* GT PSP EBOOT 0x0005e150 - leaf helper */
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

u32 gen_sg2_b3_0005e150(GenObj_sg2_b3_arg0_9baa63 *object, s32 value2)
{
  GenFrame_0005e150 frame;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  s32 state;
  u8 *handle;
  GenObj_sg2_b3_0005e150_tmp6 *entry;
  u32 result5;
  u32 result6;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_GenObjNest_0005e150_2, GT_LOAD_P(GenObj_sg2_b3_0005e150_tmp6, object->f_0)->f_3f50)->f_0_ptr) + (value2 * 0x188);
  result = gen_callee_d3d4cf_00062434((GenObj_sg2_b3_GenObjNest_0005e150_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b3_0005e150_tmp6, object->f_0)) + 0x401c), value2);
  result2 = gen_callee_48e4bf_000595b0(entry);
  frame.f_56 = (u8) result2;
  frame.f_5c = (u32) (entry->f_15 != '\0');
  frame.f_60 = value2;
  gen_callee_496001_00062654(&frame.f_60, ((void *) entry) + 4);
  gen_callee_9489db_000626b4(&frame.f_60, entry);
  handle = frame.f_40;
  frame.f_55 = (u8) entry->f_28;
  frame.f_50 = entry->f_38;
  frame.f_4c = entry->f_3c;
  frame.f_48 = entry->f_18;
  frame.f_40[0] = 0xff;
  while (handle = (u8 *) (((u8 *) handle) + 1), frame.f_3e != handle)
  {
    *handle = 0xff;
  }

  frame.f_58 = entry->f_15 == '\0';
  frame.f_57 = frame.f_58;
  result3 = gen_callee_5ad1f9_0005954c(entry);
  entry->f_4c = 2;
  result4 = gen_callee_d33984_00062174();
  gen_callee_a47c53_000621b8(result, result4, &frame.f_60, result3, result2, ((void *) entry) + 0x58);
  result6 = GT_LOAD_P(GenObj_sg2_b3_0005e150_tmp6, object->f_0)->f_5ac;
  result5 = gen_callee_d33984_00062174();
  state = gen_callee_53230d_000daa1c(result6, result, result5, 0);
  if (state == 0)
  {
    entry->f_4c = 3;
  }
  return state;
}
