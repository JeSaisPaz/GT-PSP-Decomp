/* GT PSP EBOOT 0x00172b9c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00172b9c(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8d10);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c8f68);
  FUN_1eba_0018fecc(object);
  thunk_FUN_00331254(object, 0x150, 4);
}
