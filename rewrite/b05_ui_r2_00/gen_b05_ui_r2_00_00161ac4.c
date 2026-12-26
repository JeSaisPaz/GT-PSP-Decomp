/* GT PSP EBOOT 0x00161ac4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00161ac4(Arg0Object_e142f5 *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2970);
  if (object->u32_20 != 0)
  {
    FUN_00257930(GT_LOAD_P(void, object->voidptr_20));
  }
  FUN_001b6380(object);
  thunk_FUN_00331254(object, 0x24, 4);
  return;
}
