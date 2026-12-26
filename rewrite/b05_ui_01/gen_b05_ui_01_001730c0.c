/* GT PSP EBOOT 0x001730c0 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_001730c0(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6998);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6bf0);
  FUN_1eba_001fa990(object);
  thunk_FUN_00331254(object, 0x140, 4);
}
