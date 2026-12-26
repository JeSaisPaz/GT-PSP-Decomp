/* GT PSP EBOOT 0x000f557c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f557c(Arg0Object_00cb76 *value, Arg1Object_5f5451 *value2)
{
  LocalView_p2_b03_00_000f557c_tmp *object_ptr;
  u32 result;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f557c_tmp, value->ptr_8);
  result = value2->u32_4;
  if ((object_ptr == 0) || ((((void *) object_ptr) + 0x18) == 0))
  {
    return;
  }
  GT_STORE_P(object_ptr->ptr_c , ((void *) object_ptr) + 0x18);
  FUN_002eddc8(result, object_ptr, 0x90);
  return;
}
