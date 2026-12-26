/* GT PSP EBOOT 0x00207050 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00207050(Arg0Object_339e38 *value, s32 value2)
{
  void *aux_ptr;
  value->s32_10 = value2;
  if (value2 < 0)
  {
    return;
  }
  aux_ptr = FUN_001f5c6c(value2);
  FUN_0043_001601c4(value, aux_ptr);
  return;
}
