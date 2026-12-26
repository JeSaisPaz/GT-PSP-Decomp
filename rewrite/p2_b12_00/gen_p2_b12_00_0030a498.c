/* GT PSP EBOOT 0x0030a498 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0030a498(Arg0Object_47c93c *value)
{
  if (GT_LOAD_FN(Vcall_0030a498_1, value->ptr_6c) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0030a498_1, value->ptr_6c)(value->u32_70, value);
  return;
}
