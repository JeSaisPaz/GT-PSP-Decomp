/* GT PSP EBOOT 0x003b6570 - leaf helper */
#include "g2m_b14.h"
u32 gen_g2m_b14_003b6570(u8 *value, u32 value2, Arg2Object_d48ab3 *value3, u32 value4, u32 value5, float fvalue6)
{
  (void) value4;
  (void) value5;
  (void) fvalue6;
  (void) value2;
  GT_LOAD_FN(Vcall_003b6570_1, GT_LOAD_P(Vtable_003b6570_obj1, ((LocalView_g2m_b14_003b6570_obj1 *) (value + (-0x18)))->ptr_0)->ptr_2c)((LocalView_g2m_b14_003b6570_obj1 *) (value + (-0x18)));
  value3->u32_14 = 0;
  value3->u32_10 = 0;
  return 1;
}
