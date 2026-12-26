/* GT PSP EBOOT 0x00121cd4 - leaf helper */
#include "p2r5_b04_00.h"
u32 p2r5_p2r5_b04_00_00121cd4(Arg0Object_d5c446 *value, u32 value2)
{
  u8 result;
  result = FUN_0031d410(*((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) ((((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (value->s32_c * 0x268)) + 0x60)))) + 0xf4)), value2);
  return (u8) (result);
}
