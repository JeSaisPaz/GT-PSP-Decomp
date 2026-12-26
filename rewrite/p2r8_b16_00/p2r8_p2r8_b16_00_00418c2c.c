/* GT PSP EBOOT 0x00418c2c - leaf helper */
#include "p2r8_b16_00.h"
void p2r8_p2r8_b16_00_00418c2c(u32 value, Arg1Object_2b8b0c *value2)
{
  void *aux_ptr;
  while (value2 != 0)
  {
    p2r8_p2r8_b16_00_00418c2c(value, GT_LOAD_P(void, value2->voidptr_c));
    aux_ptr = GT_LOAD_P(void, value2->voidptr_8);
    FUN_1eba_00331254(value2);
    value2 = aux_ptr;
  }

  return;
}
