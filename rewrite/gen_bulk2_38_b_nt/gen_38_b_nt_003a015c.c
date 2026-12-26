/* GT PSP EBOOT 0x003a015c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

u32 gen_38_b_nt_003a015c(GenObj_38_b_nt_arg0_9a58c8 *object)
{
  u32 result;
  s32 state;
  u32 result2;
  if (object == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_003a015c_1, GT_LOAD_P(GenVt_003a015c_object, object->f_0)->f_8)(object);
  if ((gen_u8_005710d8 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710d8), state != 0)))
  {
    if ((gen_u8_005710f0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710f0), state != 0)))
    {
      GT_STORE_P(gen_ptr_005712b0 , gen_arru8_004bb670);
      GT_STORE_P(gen_ptr_005712ac , gen_arru8_005712b4);
      gen_data_005712a8 = 0;
      gen_callee_00360494(gen_arru8_005710f0);
    }
    GT_STORE_P(gen_ptr_00571de0 , gen_arru8_005712a8);
    gen_callee_00360494(gen_arru8_005710d8);
  }
  if ((gen_u8_005710d0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_005710d0), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571ddc , gen_arru8_004bcfd8);
    GT_STORE_P(gen_ptr_00571dd8 , gen_arru8_00571de0);
    gen_data_00571dd4 = 0;
    gen_callee_00360494(gen_arru8_005710d0);
  }
  result2 = gen_callee_0039fad4(object, result, gen_arru8_00571dd4, 0);
  return result2;
}
