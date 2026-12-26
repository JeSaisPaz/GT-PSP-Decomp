/* GT PSP EBOOT 0x00343134 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_00343134(GenObj_33_a_nt_arg0_83c757 *value, void *value2, u32 value3, u8 value4)
{
  u16 result;
  u32 result2;
  u32 result3;
  u32 result4;
  s32 state;
  u32 result5;
  if (value->f_8c != '\0')
  {
    result5 = GT_LOAD_P(GenObj_33_a_nt_GenObjNest_00343134_1, value->f_38)->f_0;
    result2 = gen_callee_0033b8a8(value3);
    result = gen_callee2_0033ba54(gt_ptr_from_u32(value3));
    result3 = gen_callee_00343bc0(value2, 0);
    result4 = gen_callee_00343bb4(value2);
    state = gen_callee_00476e48(result5, result2, result, result3, result4, 1000000, value4);
    if ((-1) < state)
    {
      return 1;
    }
  }
  return 0;
}
