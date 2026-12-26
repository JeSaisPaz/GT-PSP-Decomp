/* GT PSP EBOOT 0x002b7550 - call virtual slot 0x34 on indirect object */
#include "r5u_b3.h"

u32 r5u_b3_002b7550(R5uB3VirtualSlot *slot)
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
  return GT_LOAD_FN(GtFn_R5uB3VirtualVt_f_34, GT_LOAD_P(R5uB3VirtualVt, object->f_0)->f_34)(object);
}
