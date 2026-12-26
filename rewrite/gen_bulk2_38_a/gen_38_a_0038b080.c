/* GT PSP EBOOT 0x0038b080 - leaf helper */
#include "gen_bulk2_38_a.h"

u32 gen_38_a_0038b080(GenObj_38_a_arg0_fb6330 *object)
{
  u32 result;
  s32 state;
  u32 result2;
  if (object == 0)
  {
    return 0;
  }
  result = GT_LOAD_FN(GenVfn_0038b080_1, GT_LOAD_P(GenVt_0038b080_object, object->f_0)->f_8)(object);
  if ((gen_u8_00571148 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571148), state != 0)))
  {
    if ((gen_u8_00571158 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571158), state != 0)))
    {
      if ((gen_u8_00570ff0 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00570ff0), state != 0)))
      {
        GT_STORE_P(gen_ptr_00571254 , gen_arru8_004bb5c0);
        GT_STORE_P(gen_ptr_00571250 , gen_arru8_00571258);
        gen_data_0057124c = 0;
        gen_callee_00360494(gen_arru8_00570ff0);
      }
      GT_STORE_P(gen_ptr_00571270 , gen_arru8_0057124c);
      if ((gen_u8_00571138 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571138), state != 0)))
      {
        gen_data_00571248 = 0;
        gen_data_00571244 = 0;
        gen_data_00571240 = 0;
        gen_callee_00360494(gen_arru8_00571138);
      }
      GT_STORE_P(gen_ptr_00571274 , gen_arru8_00571240);
      gen_callee_00360494(gen_arru8_00571158);
    }
    if ((gen_u8_00571150 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571150), state != 0)))
    {
      GT_STORE_P(gen_ptr_0057126c , gen_arru8_004bb5c0);
      GT_STORE_P(gen_ptr_00571268 , gen_arru8_00571270);
      gen_data_00571264 = 0;
      gen_callee_00360494(gen_arru8_00571150);
    }
    GT_STORE_P(gen_ptr_00571288 , gen_arru8_00571264);
    gen_callee_00360494(gen_arru8_00571148);
  }
  if ((gen_u8_00571140 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571140), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571284 , gen_arru8_004bb5c8);
    GT_STORE_P(gen_ptr_00571280 , gen_arru8_00571288);
    gen_data_0057127c = 0;
    gen_callee_00360494(gen_arru8_00571140);
  }
  result2 = gen_callee_0038a6c0(object, result, gen_arru8_0057127c, 0);
  return result2;
}
