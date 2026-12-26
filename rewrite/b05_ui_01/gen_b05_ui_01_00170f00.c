/* GT PSP EBOOT 0x00170f00 - leaf helper */
#include "b05_ui_01.h"
u32 gen_b05_ui_01_00170f00(Arg0Object_5e5f52 *object)
{
  Frame_00170f00 frame;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8f88);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c9174);
  FUN_fixc9b04e_003e1bc0(GT_LOAD_P(void, object->voidptr_a8), GT_LOAD_P(void, object->voidptr_ac), frame.slot_20);
  if (object->u32_a8 != 0)
  {
    FUN_5ca4_00331254(object->u32_a8);
  }
  return FUN_001d4d30(object);
}
