/* GT PSP EBOOT 0x002d8c14 - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_str_isseqloop_002d8c14(u32 value, s32 value2, s32 value3)
{
  LocalView_p2r9g_b11_00_002d8c14_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002d8c14_tmp2 *item_ptr;
  object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048cf68);
  if (object_ptr != 0)
  {
    if (object_ptr->s32_34 == 0)
    {
      return 0;
    }
    if (value2 < 0)
    {
      return 0;
    }
    if ((object_ptr->s32_38 + (-1)) < value2)
    {
      return 0;
    }
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((((u8 *) GT_LOAD_P(void, object_ptr->voidptr_34)) + (value2 * 4)) + 8)));
    if (item_ptr == 0)
    {
      return 0;
    }
    item_ptr = (LocalView_p2r9g_b11_00_002d8c14_tmp2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d8c14_tmp2, object_ptr->ptr_14)) + (u32) (__UINTPTR_TYPE__) item_ptr)));
    if ((-1) < value3)
    {
      if ((item_ptr->s32_4 + (-1)) < value3)
      {
        return 0;
      }
      item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) item_ptr) + (value3 * 4))) + 8)));
      if (item_ptr != 0)
      {
        return (*((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d8c14_tmp2, object_ptr->ptr_14)) + (u32) (__UINTPTR_TYPE__) item_ptr))))) & 1;
      }
    }
  }
  return 0;
}
