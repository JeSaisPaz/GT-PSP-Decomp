/* GT PSP EBOOT 0x0029d91c - leaf helper */
#include "r5u_core.h"

void r5u_core_0029d91c(R5uObj_0029d91c_object *object, R5uObj_0029d91c_value2 *value2)
{
  R5uFrame_0029d91c frame;
  GT_LOAD_FN(R5uVfn_0029d91c_1, GT_LOAD_P(R5uVt_0029d91c_object, object->f_0)->f_110)(object, frame.f_20, 1);
  value2->f_0 = frame.f_20[0] != '\0';
  return;
}
