/* GT PSP EBOOT 0x0039672c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u32 gen_38_b_nt_0039672c(GenObj_38_b_nt_arg0_29a8fa *object)
{
  u32 result;
  s32 state;
  u32 result2;
  if (object == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_0039672c_1, GT_LOAD_P(GenVt_0039672c_object, object->f_0)->f_8)(object);
  if ((gen_u8_00571098 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571098), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      gen_callee_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571344 , gen_arru8_005712a8);
    gen_callee_00360494(gen_arru8_00571098);
  }
  if ((gen_u8_00571090 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571090), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571340 , gen_arru8_004bb934);
    GT_STORE_P(gen_ptr_0057133c , gen_arru8_00571344);
    gen_data_00571338 = 0;
    gen_callee_00360494(gen_arru8_00571090);
  }
  result2 = gen_callee_003964c4(object, result, gen_arru8_00571338, 0);
  return result2;
}
