/* GT PSP EBOOT 0x000598cc - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_000598cc(void *value, s32 value2, s32 value3)
{
  s32 state;
  state = *((s32 *) (((value3 * 4) + value) + 0x118));
  if (state != (-1))
  {
    FUN_00093470(((value2 * 0x30) + value) + 0x58, ((value3 * 0x30) + value) + 0xb8);
    *((s32 *) (((value2 * 4) + value) + 0x44)) = state;
  }
  return;
}
