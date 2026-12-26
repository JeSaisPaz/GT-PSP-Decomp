/* GT PSP EBOOT 0x001b7bb0 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b7bb0(Arg0Object_903228 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004b4f58);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b50f4);
  FUN_00265d68(((void *) object) + 0x58);
  if (object->u32_40 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_40));
  }
  if (object->u32_3c != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_3c));
  }
  FUN_00179548(&object->voidptr_38);
  FUN_002794e4(object);
  return thunk_FUN_2d65_00257c54(object, 100, 4);
}
