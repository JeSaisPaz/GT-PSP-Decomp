/* GT PSP EBOOT 0x002d7d84 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002d7d84(void *value)
{
  s32 state;
  s32 status;
  LocalView_p2r9g_b11_00_002d7d84_ptr *object_ptr;
  LocalView_p2r9g_b11_00_002d7d84_tmp3 *item_ptr;
  s32 offset;
  s32 buffer[4];
  offset = 0;
  FUN_002e7808();
  item_ptr = (LocalView_p2r9g_b11_00_002d7d84_tmp3 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c630 * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
  object_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  state = FUN_002d739c(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
  FUN_002e782c();
  if (0 < state)
  {
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
    while (1)
    {
      offset = offset + 1;
      object_ptr = ((void *) object_ptr) + 4;
      if ((item_ptr->s32_18 != 0) && ((status = FUN_00331fd8(GT_LOAD_P(void, item_ptr->voidptr_18), value), status == 0)))
      {
        return item_ptr->u32_8;
      }
      if (state <= offset)
        break;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7d84_tmp3, object_ptr->ptr_0);
    }

  }
  return 0;
}
