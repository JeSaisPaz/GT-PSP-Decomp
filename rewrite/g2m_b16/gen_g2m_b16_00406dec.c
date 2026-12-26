/* GT PSP EBOOT 0x00406dec - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00406dec(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 pair[2];
  pair[0] = gen_arru32_00489878[0];
  pair[1] = gen_arru32_00489878[1];
  FUN_00406c4c(value1, value2, value3, value4, pair);
  return;
}
