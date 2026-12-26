/* GT PSP EBOOT 0x00313924 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00313924(void)
{
  GenFrame_00313924 frame;
  u32 result;
  if (gen_data_0055eb40 == 0)
  {
    GT_STORE_P(frame.f_20 , gen_code_00313444);
    GT_STORE_P(frame.f_1c , gen_arru8_0055d12c);
    GT_STORE_P(frame.f_14 , (u8 *) 0x2800);
    GT_STORE_P(frame.f_18 , 0);
    result = gen_callee_0032a314(3, 2);
    result = gen_callee_0032a134(result);
    gen_data_0055eb40 = gen_callee_0031792c(&frame.f_20, &frame.f_18, result, 0);
  }
  if (gen_data_0055eb3c == 0)
  {
    GT_STORE_P(frame.f_14 , gen_arru8_0055d12c);
    GT_STORE_P(frame.f_18 , gen_code_003134c8);
    result = gen_callee_0032a314(3, 0xffffffff);
    result = gen_callee_0032a134(result);
    gen_data_0055eb3c = gen_callee_0031796c(&frame.f_18, result, 0);
  }
  return;
}
