/* GT PSP EBOOT 0x000f7e28 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7e28(Arg0Object_d8d700 *value, Arg1Object_9d3597 *value2, u32 value3)
{
  s32 result;
  result = FUN_00317e58(value2->u32_10);
  GT_STORE_P(value->ptr_2c , ((u8 *) (((void *) value) + 0x10)) + (result * 8));
  FUN_000f7dc0(value, value2, value3, 0, 0, 0.0f, 0.0f, 0, 0.0f);
  return;
}
