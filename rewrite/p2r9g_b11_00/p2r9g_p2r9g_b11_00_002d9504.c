/* GT PSP EBOOT 0x002d9504 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002d9504(void)
{
  s32 offset;
  LocalView_p2r9g_b11_00_002d9504_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002d9504_ptr *item_ptr;
  s32 buffer[4];
  FUN_af41_002d92ac(gen_arru32_0053c654);
  gen_data_0053c668 = 0;
  GT_STORE_P(gen_ptr_0053c66c , 0);
  object_ptr = (LocalView_p2r9g_b11_00_002d9504_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c630 * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
  item_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  offset = FUN_002d739c(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
  if (0 < offset)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
    while (1)
    {
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + 4;
      FUN_002d941c(object_ptr);
      if (object_ptr->s32_70 != 0)
      {
        object_ptr = (void *) FUN_a6f5_002d92c4(gen_arru32_0053c654, object_ptr, gen_arru8_0048ce14);
        GT_STORE_P(gen_ptr_0053c66c , ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053c66c)))));
      }
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d9504_tmp2, item_ptr->ptr_0);
    }

  }
  return;
}
