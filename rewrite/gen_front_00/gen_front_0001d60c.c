/* GT PSP EBOOT 0x0001d60c - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0001d60c(u32 value, s32 value2, GenObj_front_arg2_b0d5b9 *value3)
{
  GenFrame_0001d60c frame;
  s32 state;
  u32 result;
  GenObj_front_0001d60c_ptr *entry;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  gen_callee_00294674(frame.f_1c, value3);
  gen_callee2_002943e8(frame.f_20, frame.f_1c);
  if (value2 != 1)
  {
    entry = GT_LOAD_P(GenObj_front_0001d60c_ptr, value3->f_4);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004955ec);
    }
    state = GT_LOAD_FN(GenVfn_0001d60c_1, GT_LOAD_P(GenVt_0001d60c_ptr, entry->f_0)->f_3c)(entry);
    result = 0;
    if (state == 0)
      goto label_1;
  }
  result = 1;
  label_1:
  gen_calleefix1_0001d558(frame.f_20, gen_func_0001dadc, result);

  gen_callee2_002579ec(frame.f_20);
  gen_callee2_002579ec(frame.f_1c);
  return;
}
