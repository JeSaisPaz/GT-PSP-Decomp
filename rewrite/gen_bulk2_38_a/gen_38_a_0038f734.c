/* GT PSP EBOOT 0x0038f734 - leaf helper */
#include "gen_bulk2_38_a.h"

u32 gen_38_a_0038f734(GenObj_38_a_arg0_79602b *object)
{
  u32 result;
  s32 state;
  u32 result2;
  if (object == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_0038f734_1, GT_LOAD_P(GenVt_0038f734_object, object->f_0)->f_8)(object);
  if ((gen_u8_00571068 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571068), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      gen_callee_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_005712c4 , gen_arru8_005712a8);
    gen_callee_00360494(gen_arru8_00571068);
  }
  if ((gen_u8_00571060 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571060), state != 0)))
  {
    GT_STORE_P(gen_ptr_005712c0 , gen_arru8_004bb670);
    GT_STORE_P(gen_ptr_005712bc , gen_arru8_005712c4);
    gen_data_005712b8 = 0;
    gen_callee_00360494(gen_arru8_00571060);
  }
  result2 = gen_callee_0038f430(object, result, gen_arru8_005712b8, 0);
  return result2;
}
