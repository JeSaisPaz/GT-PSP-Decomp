/* GT PSP EBOOT 0x002df0e0 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002df0e0(Arg0Object_f60a38 *value, s32 value2)
{
  s32 offset;
  offset = FUN_656a_002d69a0((s32) value->s16_1c);
  return (u8) (*((u8 *) ((__INTPTR_TYPE__) (offset + value2))));
}
