/* GT PSP EBOOT 0x00279140 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00279140(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_00279140 frame;
  u32 result;
  GenFp_00279140_ptr word;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_002783a4(&frame.f_30, gt_ptr_from_u32(value2));
    gen_callee_00268410(frame.f_2c, value4);
    if (GT_LOAD_P(GenObj_26_c_00279140_obj1, frame.f_30) == 0)
    {
      gen_callee_00257b7c(gen_str_004ad360);
    }
    word = GT_LOAD_FN(GenFp_00279140_ptr, GT_LOAD_P(GenVt_00279140_obj1, GT_LOAD_P(GenObj_26_c_00279140_obj1, frame.f_30)->f_0)->f_108);
    if (frame.f_2c[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ad370);
    }
    result = gen_callee_00267f80(frame.f_2c[0]);
    (*word)(GT_LOAD_P(GenObj_26_c_00279140_obj1, frame.f_30), result);
    gen_callee_002579ec(frame.f_2c);
    gen_callee2_002579ec(&frame.f_30);
  }
  return;
}
