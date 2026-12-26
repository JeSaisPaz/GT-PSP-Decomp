/* GT PSP EBOOT 0x002b7ae0 - call virtual slot 0x18 on indirect object */
#include "r5u_b3.h"

__attribute__((optimize("no-optimize-sibling-calls"))) u32 r5u_b3_002b7ae0(R5uB3VirtualSlot *slot, u32 value2, u32 value3)
{
  R5uB3VirtualObj *object;
  if (slot == 0)
  {
    return 0;
  }
  object = GT_LOAD_P(R5uB3VirtualObj, slot->f_0);
  if (object == 0)
  {
    return 0;
  }
  return GT_LOAD_FN(GtFn_R5uB3VirtualVt_f_18, GT_LOAD_P(R5uB3VirtualVt, object->f_0)->f_18)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
}
