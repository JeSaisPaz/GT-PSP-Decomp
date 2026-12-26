/* GT PSP EBOOT 0x002e5540 - leaf helper */
#include "p2r9g_b11_00.h"
LocalView_p2r9g_b11_00_002e5540_tmp *p2r9g_p2r9g_b11_00_002e5540(u32 value, s32 value2, void *value3)
{
  LocalView_p2r9g_b11_00_002e5540_tmp *object_ptr;
  s32 offset;
  void *aux_ptr;
  s32 delta;
  void *temp_ptr;
  aux_ptr = (((u8 *) value3) + value2) + (-1);
  object_ptr = 0;
  /* slt: signed compare, so a null base with value2 == 0 (end -1) is rejected */
  if ((value < 8) && (value2 <= (s32) gt_u32_from_ptr(aux_ptr)))
  {
    delta = value * 0x10;
    temp_ptr = (((u8 *) aux_ptr) - value2) + 1;
    *((s32 *) (((u8 *) gen_arrs32_0053ca50) + delta)) = value2;
    object_ptr = (LocalView_p2r9g_b11_00_002e5540_tmp *) (void *) (((u8 *) gen_arrs32_0053cab8) + (value * 0x200));
    offset = 0x1f;
    *((s32 *) (((u8 *) gen_arrs32_0053ca44) + delta)) = value2;
    *((u32 *) (((u8 *) gen_arrs32_0053ca48) + delta)) = gt_u32_from_ptr(aux_ptr);
    *((u32 *) (((u8 *) gen_arrs32_0053ca4c) + delta)) = gt_u32_from_ptr(temp_ptr);
    do
    {
      offset = offset + (-1);
      object_ptr->s32_c = value2;
      GT_STORE_P(object_ptr->ptr_10 , (void *) aux_ptr);
      GT_STORE_P(object_ptr->ptr_14 , (void *) temp_ptr);
      object_ptr->s32_18 = value2;
      object_ptr = (void *) (&object_ptr->ptr_10);
    }
    while ((-1) < offset);
    object_ptr = value3;
  }
  return object_ptr;
}
