/* GT PSP EBOOT 0x003a0a78 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u32 gen_38_b_nt_003a0a78(GenObj_38_b_nt_arg0_22101a *object)
{
  u32 result;
  s32 state;
  u32 result2;
  if (object == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_003a0a78_1, GT_LOAD_P(GenVt_003a0a78_object, object->f_0)->f_8)(object);
  if ((gen_u8_00571088 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571088), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      gen_callee_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571330 , gen_arru8_005712a8);
    gen_callee_00360494(gen_arru8_00571088);
  }
  if ((gen_u8_00571080 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571080), state != 0)))
  {
    GT_STORE_P(gen_ptr_0057132c , gen_arru8_004bb930);
    GT_STORE_P(gen_ptr_00571328 , gen_arru8_00571330);
    gen_data_00571324 = 0;
    gen_callee_00360494(gen_arru8_00571080);
  }
  result2 = gen_callee_003a0830(object, result, gen_arru8_00571324, 0);
  return result2;
}
