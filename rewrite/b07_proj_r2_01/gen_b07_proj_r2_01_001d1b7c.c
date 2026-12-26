/* GT PSP EBOOT 0x001d1b7c - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d1b7c(Arg0Object_881958 *value, s32 value2)
{
  if (value2 != 0)
  {
    FUN_00257a08(value2);
  }
  if (value->s32_24 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, value->voidptr_24));
  }
  value->s32_24 = value2;
  return;
}
