/* GT PSP EBOOT 0x00076ae4 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00076ae4(void *value, s32 value2, u32 value3)
{
  s32 state;
  state = *((s32 *) (((value2 * 0x38) + value) + 0x60));
  if (state == 0)
  {
    return;
  }
  FUN_000a01e8(state, value3);
  return;
}
