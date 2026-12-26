/* GT PSP EBOOT 0x00310ef4 - leaf helper */
#include "g2m_b12.h"
u32 gen_g2m_b12_00310ef4(u32 value, u32 value2, u32 value3)
{
  s32 state;
  u32 result;
  (void) value;
  state = sceIoRename_00476838(value2, value3);
  if (state < 0)
  {
    result = FUN_0031430c(state);
    return result;
  }
  return 0;
}
