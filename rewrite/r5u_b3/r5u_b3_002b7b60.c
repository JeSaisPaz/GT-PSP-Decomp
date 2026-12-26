/* GT PSP EBOOT 0x002b7b60 - resolve virtual name or default string */
#include "r5u_b3.h"

u8 *r5u_b3_002b7b60(R5uB3VirtualSlot *slot)
{
  R5uB3VirtualObj *object;
  if (slot == 0)
  {
    return r5u_data_0048c5f4;
  }
  object = GT_LOAD_P(R5uB3VirtualObj, slot->f_0);
  if (object == 0)
  {
    return r5u_data_0048c5f4;
  }
  return GT_LOAD_FN(GtFn_R5uB3VirtualVt_f_30, GT_LOAD_P(R5uB3VirtualVt, object->f_0)->f_30)(object);
}
