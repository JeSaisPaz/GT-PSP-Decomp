/* GT PSP EBOOT 0x001730a4 - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_001730a4(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_38 , gen_tbl_004c6bf0);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c6998);
  return FUN_001fa990(object);
}
