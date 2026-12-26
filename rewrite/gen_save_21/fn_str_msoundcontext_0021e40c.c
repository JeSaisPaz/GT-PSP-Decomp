/* GT PSP EBOOT 0x0021e40c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_msoundcontext_0021e40c(u8 *object, s32 value2, GenObj_save_21_arg2_18bb78 *object3)
{
  GenFrame_0021e40c frame;
  s32 offset;
  GenObj_save_21_0021e40c_ptr *entry;
  u32 result;
  result = 0x80;
  gen_callee_f5954a_0021e304(frame.f_30);
  if (0 < value2)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021e40c_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6a48);
    }
    result = GT_LOAD_FN(GenVfn_0021e40c_1, GT_LOAD_P(GenVt_0021e40c_ptr, entry->f_0)->f_3c)(entry);
  }
  offset = frame.f_30[0];
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6a84);
  }
  gen_callee_f20de3_002b46b0(offset + 0x14, result);
  if (((void *) object) != frame.f_30)
  {
    gen_callee_421647_00257ad8(object, frame.f_30[0]);
  }
  return gen_callee_5725f3_002579ec(frame.f_30);
}
