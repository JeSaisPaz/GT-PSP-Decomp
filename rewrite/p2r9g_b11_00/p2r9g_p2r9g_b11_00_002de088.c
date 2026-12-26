/* GT PSP EBOOT 0x002de088 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002de088(s32 value)
{
  u16 result;
  s32 offset;
  LocalView_p2r9g_b11_00_002de088_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002de088_ptr *item_ptr;
  s32 buffer[4];
  FUN_002e7808();
  object_ptr = (LocalView_p2r9g_b11_00_002de088_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
  item_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  offset = FUN_192f_002da268(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
  FUN_002e782c();
  if (0 < offset)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
    while (1)
    {
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + 4;
      if ((((value != 0) && ((-1) < object_ptr->s16_12)) && (GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002de088_1, object_ptr->ptr_94) != 0)) && ((*(s8 *) (void *) &GT_LOAD_P(LocalView_p2r9g_b11_00_NestedView_002de088_1, object_ptr->ptr_94)->u32_0) != '\0'))
      {
        result = FUN_f5f9_002d9800((u32) object_ptr->s16_12, *((u32 *) (((u8 *) object_ptr) + 148)));
        object_ptr->u16_28 = result;
      }
      FUN_002d9f88(object_ptr, 1);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002de088_tmp2, item_ptr->ptr_0);
    }

  }
  return;
}
