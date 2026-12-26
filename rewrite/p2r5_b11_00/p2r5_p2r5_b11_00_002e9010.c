/* GT PSP EBOOT 0x002e9010 - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002e9010(Arg0Object_b9d384 *value, u32 value2)
{
  u32 state;
  state = value->s32_60a8 + value2;
  value->u32_60a8 = state;
  value->u32_60ac = (value->s32_60ac + (((s32) value2) >> 0x1f)) + ((u32) (state < value2));
  if (value->s32_2098 == 0)
  {
    GenTrap();
  }
  value->s32_2094 = GenSrem((s32) (value->s32_2094 + (value2 * 4)), value->s32_2098);
  sceKernelWaitSema_00476a20(value->u32_1c, 1, 0);
  value->u32_209c = value->s32_209c + (value2 * (-4));
  sceKernelSignalSema_00476a08(value->u32_1c, 1);
  return;
}
