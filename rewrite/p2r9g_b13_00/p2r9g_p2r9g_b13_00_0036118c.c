/* GT PSP EBOOT 0x0036118c - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_0036118c(VtableObject_p2r9g_b13_00_004d8170 *object, u32 value2, void *value3, u32 value4, s32 value5)
{
  void *aux_ptr;
  u8 *object_bytes = (u8 *) object;
  (void) value2;
  object->u32_4 = (u32) (value5 != 0);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8170);
  if ((value3 == 0) || ((value4 & 0xff) == 0))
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
  if (value3 == 0)
  {
    aux_ptr = (void *) FUN_00360cc0();
    GT_STORE_P(object->ptr_18 , (void *) aux_ptr);
    FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x1d)), 0, 0x100);
    object->u8_1c = 0;
    FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x11d)), 0, 0x100);
    object->u8_21d = 0;
    return;
  }
  GT_STORE_P(object->ptr_18 , (void *) value3);
  FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x1d)), 0, 0x100);
  object->u8_1c = 0;
  FUN_deaa_a81c_00332018((u32) ((__UINTPTR_TYPE__) (object_bytes + 0x11d)), 0, 0x100);
  object->u8_21d = 0;
  return;
}
