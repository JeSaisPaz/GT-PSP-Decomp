/* GT PSP EBOOT 0x002e78c8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e78c8(s32 *object)
{
  if (object != 0)
  {
    if ((-1) < (*object))
    {
      sceKernelDeleteSema_004769e0(*object);
    }
    FUN_1eba_002d45c8(object);
  }
  return;
}
