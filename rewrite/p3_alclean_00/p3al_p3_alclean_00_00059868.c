/* GT PSP EBOOT 0x00059868 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00059868(void *value, s32 value2, void *value3)
{
  FUN_00093470(((value2 * 0x30) + value) + 0x58, value3);
  *((u8 *) ((value2 + value) + 0x40)) = 1;
  *((u32 *) (((value2 * 4) + value) + 0x44)) = 0xffffffff;
  return;
}
