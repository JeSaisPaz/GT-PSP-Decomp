/* GT PSP EBOOT 0x002d7fe0 - leaf helper */
#include "p2r9g_b11_00.h"
void *p2r9g_p2r9g_b11_00_002d7fe0(u32 value, s32 value2, s32 value3)
{
  LocalView_p2r9g_b11_00_002d7fe0_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002d7fe0_tmp2 *item_ptr;
  object_ptr = (void *) fn_sgxres_002d7278(value, gen_str_0048ce78);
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
    item_ptr = (LocalView_p2r9g_b11_00_002d7fe0_tmp2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object_ptr->voidptr_14)) + (u32) (__UINTPTR_TYPE__) item_ptr)));
    if (value3 < 0)
    {
      return 0;
    }
    if ((item_ptr->s32_4 + (-1)) < value3)
    {
      return 0;
    }
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) item_ptr) + (value3 * 4))) + 8)));
    if (item_ptr != 0)
    {
      return ((void *) item_ptr) + object_ptr->s32_14;
    }
  }
  return 0;
}
