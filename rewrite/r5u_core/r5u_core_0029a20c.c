/* GT PSP EBOOT 0x0029a20c - leaf helper */
#include "r5u_core.h"

void r5u_core_0029a20c(R5uObj_0029a20c_object *object, u32 value2, s32 value3)
{
  (void) value2;
  object->f_24 = value3;
  GT_LOAD_FN(R5uVfn_0029a20c_1, GT_LOAD_P(R5uVt_0029a20c_object, object->f_0)->f_20)(gt_u32_from_ptr(object), value2, value3);
  return;
}
