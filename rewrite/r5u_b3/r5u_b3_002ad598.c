/* GT PSP EBOOT 0x002ad598 - copy slice into byte array with bounds */
#include "r5u_b3.h"

void r5u_b3_002ad598(R5uB3Obj_002ad598 *object, u32 index, void *source, u32 length)
{
  u32 count;
  u32 remaining;
  count = GT_LOAD_FN(GtFn_R5uB3Vt_002ad598_f_d8, GT_LOAD_P(R5uB3Vt_002ad598, object->f_0)->f_d8)(object);
  if (count <= index)
  {
    return;
  }
  remaining = GT_LOAD_FN(GtFn_R5uB3Vt_002ad598_f_d8, GT_LOAD_P(R5uB3Vt_002ad598, object->f_0)->f_d8)(object) - index;
  if (length < remaining)
  {
    length = GT_LOAD_FN(GtFn_R5uB3Vt_002ad598_f_d8, GT_LOAD_P(R5uB3Vt_002ad598, object->f_0)->f_d8)(object) - index;
  }
  r5u_callee_00375a88(&object->f_14[index], source, length);
}
