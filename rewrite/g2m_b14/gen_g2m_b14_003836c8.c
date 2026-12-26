/* GT PSP EBOOT 0x003836c8 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003836c8(Vtable_003836c8_value *value, u32 value2, u32 value3)
{
  GT_LOAD_FN(Vcall_003836c8_1, value->ptr_14)(value2, value3, 0, 0);
  return;
}
