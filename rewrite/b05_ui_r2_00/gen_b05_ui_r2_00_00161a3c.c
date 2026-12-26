/* GT PSP EBOOT 0x00161a3c - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00161a3c(Arg0Object_e142f5 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2970);
  if (object->u32_20 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_20));
  }
  return FUN_001b6380(object);
}
