/* GT PSP EBOOT 0x0033d15c - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033d15c(GenObj_33_a_nt_arg0_baf02a *object, u32 *object2, u8 value3)
{
  u8 result;
  s32 state;
  u32 result2;
  GenFp_0033d15c_ptr word;
  u32 result3;
  result2 = *object2;
  result = gen_callee_00304a58(object2);
  object->f_936 = result;
  word = GT_LOAD_FN(GenFp_0033d15c_ptr, GT_LOAD_P(GenVt_0033d15c_object, object->f_0)->f_34);
  result3 = gen_callee_00304998(gt_ptr_from_u32(result2), value3);
  state = (*word)(object, result3);
  if (state != 0)
  {
    object->f_ac = value3;
  }
  return (u8) (state != 0);
}
