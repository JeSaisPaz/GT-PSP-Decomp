/* GT PSP EBOOT 0x002034c0 - leaf helper */
#include "p2r9g_b08_00.h"
void p2r9g_p2r9g_b08_00_002034c0(float value_float, void *value2, void *value3)
{
  u32 value = gt_fpu_bits(value_float);
  LocalView_p2r9g_b08_00_002034c0_tmp2 *object_ptr;
  LocalView_p2r9g_b08_00_002034c0_tmp2 *item_ptr;
  void *cursor;
  void *aux_ptr;
  u8 *temp_ptr;
  aux_ptr = value2 + 0x10c;
  temp_ptr = (void *) FUN_001f68a0(aux_ptr);
  if (((s32) ((__UINTPTR_TYPE__) value3)) < 0)
  {
    if (temp_ptr != 0)
    {
      cursor = 0;
      do
      {
        item_ptr = (void *) FUN_001f5b34(aux_ptr, cursor);
        cursor = cursor + 1;
        item_ptr->u32_10 = 0xffffffff;
        item_ptr->u32_c = value;
      }
      while (temp_ptr != cursor);
    }
  }
  else
  {
    if (((s32) (__INTPTR_TYPE__) ((void *) temp_ptr)) <= ((s32) (__INTPTR_TYPE__) value3))
    {
      value3 = ((void *) temp_ptr) + (-1);
    }
    object_ptr = (void *) FUN_001f5b34(aux_ptr, value3);
    object_ptr->u32_10 = 0xffffffff;
    object_ptr->u32_c = value;
  }
  FUN_00202ed8(value2);
  return;
}
