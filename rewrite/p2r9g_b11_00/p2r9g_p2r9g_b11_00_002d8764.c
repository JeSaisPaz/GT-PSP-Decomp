/* GT PSP EBOOT 0x002d8764 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002d8764(void *value, u32 *object2, void *value3, void *value4, void *value5)
{
  Frame_002d8764 frame;
  s32 state;
  s32 status;
  u32 word;
  LocalView_p2r9g_b11_00_002d8764_ptr *object_ptr;
  LocalView_p2r9g_b11_00_002d8764_tmp4 *item_ptr;
  s32 offset;
  offset = 0;
  GT_STORE_P(frame.slot_50[0] , (void *) object2);
  FUN_002e7808();
  item_ptr = (LocalView_p2r9g_b11_00_002d8764_tmp4 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c630 * 4) + 0xfU) & 0xfffffff0) - (u8 *) frame.slot_50)));
  object_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_50)));
  state = FUN_002d739c(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_50))));
  FUN_002e782c();
  if (state < 1)
  {
    label_1:
    word = 0;

  }
  else
  {
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) item_ptr) + (u32) (__UINTPTR_TYPE__) (frame.slot_50))))));
    while (1)
    {
      offset = offset + 1;
      status = fn_str_nametoreq_002d84e0(item_ptr->u32_8, value, value3, value4, value5);
      object_ptr = ((void *) object_ptr) + 4;
      if (status != 0)
        break;
      if (state <= offset)
        goto label_1;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d8764_tmp4, object_ptr->ptr_0);
    }

    if (GT_LOAD_P(LocalView_p2r9g_b11_00_002d8764_tmp4, frame.slot_50[0]) != 0)
    {
      GT_LOAD_P(LocalView_p2r9g_b11_00_002d8764_tmp4, frame.slot_50[0])->u32_0 = item_ptr->u32_8;
    }
    word = 1;
  }
  return word;
}
