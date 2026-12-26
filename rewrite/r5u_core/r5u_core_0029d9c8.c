/* GT PSP EBOOT 0x0029d9c8 - leaf helper */
#include "r5u_core.h"

void r5u_core_0029d9c8(R5uObj_0029d9c8_object *object, u32 value2)
{
  GT_LOAD_FN(R5uVfn_0029d9c8_1, GT_LOAD_P(R5uVt_0029d9c8_object, object->f_0)->f_110)(object, value2, 1);
  return;
}
