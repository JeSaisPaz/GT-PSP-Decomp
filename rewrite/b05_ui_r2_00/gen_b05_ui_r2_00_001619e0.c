/* GT PSP EBOOT 0x001619e0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001619e0(Arg0Object_e2b72f *object, u32 value2, s32 value3)
{
  (void) value2;
  FUN_001b5ea4(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2970);
  object->u32_20 = value3;
  if (value3 == 0)
  {
    return;
  }
  FUN_00257a08(value3);
  return;
}
