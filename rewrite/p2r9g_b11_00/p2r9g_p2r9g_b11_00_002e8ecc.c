/* GT PSP EBOOT 0x002e8ecc - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002e8ecc(Arg0Object_6eb1a6 *value, s32 value2, s32 value3)
{
  s32 offset;
  s32 delta;
  s32 distance;
  value3 = value3 * 4;
  distance = 0;
  if (0 < value3)
  {
    offset = value->s32_2098;
    do
    {
      delta = offset - value->s32_2090;
      if ((value3 - distance) < delta)
      {
        delta = value3 - distance;
      }
      FUN_2d65_00375a88((Arg0Object_6eb1a6 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) value)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_2090))))) + 0x20a0)), value2 + distance, delta);
      offset = value->s32_2098;
      distance = distance + delta;
      if (offset == 0)
      {
        GenTrap();
      }
      value->s32_2090 = GenSrem(value->s32_2090 + delta, offset);
    }
    while (distance < value3);
  }
  sceKernelWaitSema_00476a20(value->u32_1c, 1, 0);
  value->s32_209c = value->s32_209c + value3;
  sceKernelSignalSema_00476a08(value->u32_1c, 1);
  return;
}
