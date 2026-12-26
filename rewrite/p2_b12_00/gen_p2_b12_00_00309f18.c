/* GT PSP EBOOT 0x00309f18 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00309f18(Arg0Object_426495 *value)
{
  if (GT_LOAD_FN(Vcall_00309f18_1, value->ptr_74) == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_00309f18_1, value->ptr_74)(value->u32_78, value);
  return;
}
