/* GT PSP EBOOT 0x0024e7e8 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024e7e8(R4uObj_0024e7e8_object *object, s32 value2)
{
  s32 offset;
  offset = GT_LOAD_FN(R4uVfn_0024e7e8_1, GT_LOAD_P(R4uVt_0024e7e8_object, object->f_0)->f_124)(object, gt_ptr_from_u32(value2));
  return ((offset - 1U) + value2) & (~(offset - 1U));
}
