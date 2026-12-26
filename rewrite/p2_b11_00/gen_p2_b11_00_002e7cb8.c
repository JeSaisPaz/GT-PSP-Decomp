/* GT PSP EBOOT 0x002e7cb8 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002e7cb8(Arg0Object_be8242 *object)
{
  if (object->s32_0 != 0)
  {
    sceKernelWaitThreadEnd_004769d8(object->s32_c, 0);
    sceKernelDeleteThread_00476aa0(object->s32_c);
    object->s32_c = -1;
    FUN_5ca4_002d45c8(object->s32_20);
    object->s32_20 = 0;
    object->s32_24 = 0;
  }
  return;
}
