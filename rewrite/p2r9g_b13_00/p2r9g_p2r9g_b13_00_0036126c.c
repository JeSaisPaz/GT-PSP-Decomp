/* GT PSP EBOOT 0x0036126c - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_0036126c(VtableObject_p2r9g_b13_00_004d8170 *object, void *value2, u32 value3, s32 value4)
{
  void *aux_ptr;
  u8 *object_bytes = (u8 *) object;
  object->u32_4 = (u32) (value4 != 0);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8170);
  if ((value2 == 0) || ((value3 & 0xff) == 0))
  {
    object->u8_c = 0;
    object->u32_10 = 0;
    object->u32_14 = 0;
  }
  else
  {
    object->u8_c = 1;
    object->u32_10 = 0;
    object->u32_14 = 0;
  }
  if (value2 == 0)
  {
    aux_ptr = (void *) FUN_00360cc0();
    GT_STORE_P(object->ptr_18 , (void *) aux_ptr);
    FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x1d)), 0, 0x100);
    object->u8_1c = 0;
    FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x11d)), 0, 0x100);
    object->u8_21d = 0;
    return;
  }
  GT_STORE_P(object->ptr_18 , (void *) value2);
  FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x1d)), 0, 0x100);
  object->u8_1c = 0;
  FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x11d)), 0, 0x100);
  object->u8_21d = 0;
  return;
}
