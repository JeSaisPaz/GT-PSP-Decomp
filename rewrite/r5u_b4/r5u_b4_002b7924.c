/* GT PSP EBOOT 0x002b7924 - return first nonzero 0x00573188 slot 0x20 result */
#include "r5u_b4.h"

u32 r5u_b4_002b7924(u32 value)
{
  R5uB4Node_00573188 *node;
  R5uB4Obj_00573188 *object;
  u32 result;
  for (node = GT_LOAD_P(R5uB4Node_00573188, r5u_ptr_00573188); node != 0; node = GT_LOAD_P(R5uB4Node_00573188, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_00573188, node->f_4);
    result = GT_LOAD_FN(GtFn_R5uB4Vt_00573188_f_20, GT_LOAD_P(R5uB4Vt_00573188, object->f_0)->f_20)(object, value);
    if (result != 0)
    {
      return result;
    }
  }
  return 0;
}
