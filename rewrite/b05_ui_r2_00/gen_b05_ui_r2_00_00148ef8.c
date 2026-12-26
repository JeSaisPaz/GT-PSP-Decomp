/* GT PSP EBOOT 0x00148ef8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00148ef8(Arg0Object_8ec4ba *object)
{
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2818);
  if (object->u32_4 == 0)
  {
    return;
  }
  FUN_00148e2c(object);
  return;
}
