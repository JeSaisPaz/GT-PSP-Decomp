/* GT PSP EBOOT 0x00310f2c - leaf helper */
#include "g2m_b12.h"
u32 gen_g2m_b12_00310f2c(u32 value, u32 value2)
{
  s32 state;
  u32 result;
  (void) value;
  state = sceIoMkdir_00476810(value2, 0x1ed);
  if (state < 0)
  {
    result = FUN_0031430c(state);
    return result;
  }
  return 0;
}
