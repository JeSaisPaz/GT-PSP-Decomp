/* GT PSP EBOOT 0x001b9168 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b9168(Arg0Object_8d3c25 *value)
{
  LocalView_p2_b06_01_001b9168_tmp *object_ptr;
  FUN_00279398(value);
  if (value->s32_40 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, value->voidptr_40));
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001b9168_tmp, value->ptr_5c);
  value->u32_40 = 0;
  if (object_ptr == 0)
  {
    return;
  }
  FUN_003fada4(object_ptr, object_ptr->u32_8);
  thunk_FUN_2d65_00257c54(object_ptr, 0x240, 4);
  return;
}
