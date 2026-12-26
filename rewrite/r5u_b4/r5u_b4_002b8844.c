/* GT PSP EBOOT 0x002b8844 - return first nonzero 0x00573190 slot 0x10 result */
#include "r5u_b4.h"

u32 r5u_b4_002b8844(u32 value1, u32 value2)
{
  R5uB4Node_00573190 *node;
  R5uB4Obj_00573190 *object;
  u32 result;
  for (node = GT_LOAD_P(R5uB4Node_00573190, r5u_ptr_00573190); node != 0; node = GT_LOAD_P(R5uB4Node_00573190, node->f_0))
  {
    object = GT_LOAD_P(R5uB4Obj_00573190, node->f_4);
    result = GT_LOAD_FN(GtFn_R5uB4Vt_00573190_f_10, GT_LOAD_P(R5uB4Vt_00573190, object->f_0)->f_10)(object, value1, value2);
    if (result != 0)
    {
      return result;
    }
  }
  return 0;
}
