/* GT PSP EBOOT 0x00080df4 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00080df4(void *value, u32 value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  u32 *aux_ptr;
  aux_ptr = (((((s32) value2) >> 5) * 4) + value) + 0x198;
  if (value3 == '\0')
  {
    *aux_ptr = (*aux_ptr) & (~(1 << (value2 & 0x1f)));
  }
  else
    if (((-1) < ((s32) value2)) && (((s32) value2) < 0x400))
  {
    *aux_ptr = (*aux_ptr) | (1 << (value2 & 0x1f));
    return;
  }
  return;
}
