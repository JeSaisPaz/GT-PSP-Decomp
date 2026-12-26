/* GT PSP EBOOT 0x00406be4 - leaf helper */
#include "g2m_b16.h"
void gen_g2m_b16_00406be4(u32 value1, u32 value2, u32 value3, u32 value4)
{
  u32 pair[2];
  pair[0] = gen_arru32_00489848[0];
  pair[1] = gen_arru32_00489848[1];
  FUN_00406ae0(value1, value2, value3, value4, pair);
  return;
}
