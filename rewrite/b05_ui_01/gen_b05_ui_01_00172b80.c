/* GT PSP EBOOT 0x00172b80 - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_00172b80(Arg0Object_43b08d *object)
{
  GT_STORE_P(object->ptr_38 , gen_tbl_004c8f68);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8d10);
  return FUN_0018fecc(object);
}
