/* GT PSP EBOOT 0x0022b530 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022b530(u8 *object, u32 value2, s32 value3, GenObj_save_22_arg3_4ba5da *object4)
{
  GenFrame_0022b530 frame;
  u32 result;
  GenObj_save_22_0022b530_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_22_0022b530_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8378);
    }
    result = GT_LOAD_FN(GenVfn_0022b530_1, GT_LOAD_P(GenVt_0022b530_ptr, entry->f_0)->f_3c)(entry);
    result = gen_callee_c75063_00306b0c(result);
    gen_callee_be5e01_00281b1c(frame.f_20, result);
    if (((void *) object) != frame.f_20)
    {
      gen_callee_421647_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
