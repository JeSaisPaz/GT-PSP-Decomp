/* GT PSP EBOOT 0x0034a878 - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_0034a878(GenObj_33_c_arg0_58271b *value, GenObj_33_c_arg1_af4f39 *object2, GenObj_33_c_arg0_58271b *value3)
{
  gen_callee_0034a734(value, object2);
  value->f_30 = value->f_30 + (((object2->f_0 * value3->f_30) + (object2->f_10 * value3->f_34)) + (object2->f_20 * value3->f_38));
  value->f_34 = value->f_34 + (((object2->f_4 * value3->f_30) + (object2->f_14 * value3->f_34)) + (object2->f_24 * value3->f_38));
  value->f_38 = value->f_38 + (((object2->f_8 * value3->f_30) + (object2->f_18 * value3->f_34)) + (object2->f_28 * value3->f_38));
  value->f_3c = value->f_3c + (((object2->f_c * value3->f_30) + (object2->f_1c * value3->f_34)) + (object2->f_2c * value3->f_38));
  return;
}
