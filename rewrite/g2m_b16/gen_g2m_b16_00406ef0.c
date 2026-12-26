/* GT PSP EBOOT 0x00406ef0 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00406ef0(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 pair[2];
  pair[0] = gen_arru32_00489880[0];
  pair[1] = gen_arru32_00489880[1];
  FUN_00406e20(value1, value2, value3, value4, pair);
  return;
}
