/* GT PSP EBOOT 0x002d941c - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002d941c(Arg0Object_779a62 *value)
{
  s32 offset;
  LocalView_p2r9g_b11_00_002d941c_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002d941c_ptr *item_ptr;
  s32 buffer[4];
  FUN_002d92ac(((void *) value) + 0x78);
  if ((GT_LOAD_P(LocalView_p2r9g_b11_00_002d941c_tmp2, value->ptr_18) != 0) && ((*(s8 *) (void *) &GT_LOAD_P(LocalView_p2r9g_b11_00_002d941c_tmp2, value->ptr_18)->u32_0) != '\0'))
  {
    object_ptr = (LocalView_p2r9g_b11_00_002d941c_tmp2 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c630 * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
    item_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
    offset = FUN_002d739c(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
    if (0 < offset)
    {
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) object_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
      while (1)
      {
        offset = offset + (-1);
        item_ptr = ((void *) item_ptr) + 4;
        if (object_ptr->s32_70 != 0)
        {
          object_ptr = (void *) FUN_002d92c4(((void *) value) + 0x78, object_ptr, GT_LOAD_P(LocalView_p2r9g_b11_00_002d941c_tmp2, value->ptr_18));
          GT_STORE_P(gen_ptr_0053c668 , ((u32) ((__UINTPTR_TYPE__) object_ptr)) + GT_LOAD_P(void, gen_ptr_0053c668));
        }
        if (offset == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d941c_tmp2, item_ptr->ptr_0);
      }

    }
  }
  return;
}
