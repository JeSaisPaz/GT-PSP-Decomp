/* GT PSP EBOOT 0x00307870 - leaf helper */
#include "g2m_b12.h"
s32 gen_g2m_b12_00307870(void *value, u32 *object2)
{
  u32 word;
  word = *object2;
  return FUN_00331fd8(value, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
}
