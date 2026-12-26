/* GT PSP EBOOT 0x0029d99c - leaf helper */
#include "r5u_core.h"

void *r5u_core_0029d99c(R5uObj_0029d99c_object *object, u8 value2)
{
  R5uFrame_0029d99c frame;
  frame.f_20[0] = value2;
  return GT_LOAD_FN(R5uVfn_0029d99c_1, GT_LOAD_P(R5uVt_0029d99c_object, object->f_0)->f_10c)(object, frame.f_20, 1);
}
