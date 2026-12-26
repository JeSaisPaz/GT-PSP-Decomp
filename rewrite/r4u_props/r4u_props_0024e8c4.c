/* GT PSP EBOOT 0x0024e8c4 - leaf helper */
#include "r4u_props.h"

u32 r4u_props_0024e8c4(u32 value, u32 *object2)
{
  R4uObj_0024e8c4_ptr *entry;
  u32 result;
  (void) value;
  entry = r4u_callee_00277cc0(gt_ptr_from_u32(value));
  result = r4u_callee_00325e00(*object2, GT_LOAD_P(R4uObjNest_0024e8c4_1, entry->f_0)->f_4, *((u32 *) (void *) (GT_LOAD_P(u8, GT_LOAD_P(R4uObjNest_0024e8c4_1, entry->f_0)->f_4_ptr) + (-0xc))));
  *object2 = result;
  return result;
}
