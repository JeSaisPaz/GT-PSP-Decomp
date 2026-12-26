/* GT PSP EBOOT 0x003e0c90 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003e0c90(Vtable_003e0c90_value *value, u32 value2)
{
  GT_LOAD_FN(Vcall_003e0c90_1, value->ptr_14)(value2, 0, 0);
  return;
}
