/* GT PSP EBOOT 0x002ad548 - byte element at index */
#include "r5u_b1.h"

u8 *r5u_b1_002ad548(R5uB1Obj_002abdc4 *object, u32 index)
{
  u32 count;
  count = GT_LOAD_FN(GtFn_R5uB1Vt_002abdc4_f_d8, GT_LOAD_P(R5uB1Vt_002abdc4, object->f_0)->f_d8)(object);
  if (index < count)
  {
    return &object->f_14[index];
  }
  return 0;
}
