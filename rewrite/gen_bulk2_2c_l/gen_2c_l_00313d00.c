/* GT PSP EBOOT 0x00313d00 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00313d00(s32 value, s32 value2)
{
  GenFrame_00313d00 frame;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_callee_00313c44(gen_arru32_0055ebd8);
      GT_STORE_P(gen_ptr_0055ebd0 , GT_LOAD_P(void, gen_ptr_00573350));
      GT_STORE_P(gen_ptr_00573350 , gen_arru8_0055ebd0);
      GT_STORE_P(gen_ptr_0055ebd4 , gen_arru8_0055ebd8);
      GT_STORE_P(frame.f_20 , gen_arru8_0055ec88);
      GT_STORE_P(frame.f_1c , GT_LOAD_P(void, gen_ptr_004dca2c));
      gen_callee_0032797c(gen_arru8_0055eb80, &frame.f_20);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_00327910(gen_arru8_0055eb80);
    gen_callee_00313cbc(gen_arru32_0055ebd8);
  }
  return;
}
