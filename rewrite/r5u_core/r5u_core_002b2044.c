/* GT PSP EBOOT 0x002b2044 - leaf helper */
#include "r5u_core.h"

R5uObj_002b2044_object *r5u_core_002b2044(R5uObj_002b2044_object *object, R5uObj_002b2044_object2 *object2, u32 value3)
{
  r5u_callee_002911b8(object, value3);
  GT_LOAD_FN(R5uVfn_002b2044_1, GT_LOAD_P(R5uVt_002b2044_object2, object2->f_0)->f_108)(object2, GT_LOAD_P(R5uObjNest_002b2044_1, object->f_0)->f_14, value3);
  return object;
}
