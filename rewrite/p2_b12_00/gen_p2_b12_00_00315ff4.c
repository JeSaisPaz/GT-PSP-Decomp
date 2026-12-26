/* GT PSP EBOOT 0x00315ff4 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00315ff4(Arg0Object_357092 *value)
{
  if (GT_LOAD_FN(Vcall_00315ff4_1, value->ptr_18) != 0)
  {
    GT_LOAD_FN(Vcall_00315ff4_1, value->ptr_18)(value->u32_1c);
  }
  FUN_00315fec(((void *) value) + 0x10);
  return;
}
