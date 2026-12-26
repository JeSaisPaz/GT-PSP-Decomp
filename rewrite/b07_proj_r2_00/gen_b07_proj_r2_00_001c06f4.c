/* GT PSP EBOOT 0x001c06f4 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c06f4(Arg0Object_a11cdd *value, void *value2)
{
  float value_f;
  u32 result;
  value_f = FUN_001a4bf4(value);
  result = FUN_6208_00160254(value_f, value2);
  value->u32_180 = result;
  FUN_00353de8(result);
  return;
}
