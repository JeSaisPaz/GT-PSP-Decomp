/* GT PSP EBOOT 0x0024e7a8 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024e7a8(u32 value, R4uObj_0024e7a8_object2 *object2, u32 value3)
{
  GT_LOAD_FN(R4uVfn_0024e7a8_1, GT_LOAD_P(R4uVt_0024e7a8_object2, object2->f_0)->f_128)(gt_ptr_from_u32(value), object2, gt_ptr_from_u32(value3));
  return value;
}
