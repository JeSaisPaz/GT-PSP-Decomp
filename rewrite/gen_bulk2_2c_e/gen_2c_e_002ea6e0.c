/* GT PSP EBOOT 0x002ea6e0 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002ea6e0(s32 *object)
{
  s32 offset;
  offset = 0;
  do
  {
    offset = offset + 1;
    if ((*object) != 0)
    {
      return;
    }
    sceKernelDelayThread(100000);
  }
  while (offset < 10);
  return;
}
