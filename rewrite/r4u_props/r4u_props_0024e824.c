/* GT PSP EBOOT 0x0024e824 - leaf helper */
#include "r4u_props.h"

s32 r4u_props_0024e824(R4uObj_0024e824_object *object, u32 value2)
{
  s32 offset;
  s32 offset2;
  offset = r4u_callee_0024e7e8(object, value2);
  offset2 = GT_LOAD_FN(R4uVfn_0024e824_1, GT_LOAD_P(R4uVt_0024e824_object, object->f_0)->f_120)(object);
  return offset + offset2;
}
