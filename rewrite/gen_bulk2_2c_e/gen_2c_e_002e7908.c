/* GT PSP EBOOT 0x002e7908 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e7908(u32 *object)
{
  if (object != 0)
  {
    sceKernelWaitSema(*object, 1, 0);
  }
  return;
}
