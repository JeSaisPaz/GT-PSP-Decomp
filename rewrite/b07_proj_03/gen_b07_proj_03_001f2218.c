/* GT PSP EBOOT 0x001f2218 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f2218(Arg0Object_9a0284 *value, void *value2)
{
  u32 result;
  s32 state;
  GT_STORE_P(value->ptr_78 , value2);
  result = FUN_00202e14();
  state = FUN_2973_00272f20(value2, result);
  if (state != 0)
  {
    value->u32_9c = value->u32_78;
  }
  return;
}
