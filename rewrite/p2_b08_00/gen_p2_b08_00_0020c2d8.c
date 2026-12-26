/* GT PSP EBOOT 0x0020c2d8 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020c2d8(Arg0Object_9d7c9a *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004b5110);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b52dc);
  if (object->u32_74 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_74));
  }
  FUN_002579ec(((void *) object) + 0x70);
  FUN_002579ec(((void *) object) + 0x6c);
  FUN_002579ec(((void *) object) + 0x68);
  FUN_002579ec(((void *) object) + 0x64);
  FUN_001b7ac8(object);
  return thunk_FUN_2d65_00257c54(object, 0x78, 4);
}
