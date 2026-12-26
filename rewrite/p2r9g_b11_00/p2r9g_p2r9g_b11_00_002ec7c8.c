/* GT PSP EBOOT 0x002ec7c8 - leaf helper */
#include "p2r9g_b11_00.h"
u32 p2r9g_p2r9g_b11_00_002ec7c8(u32 value, s32 value2)
{
  LocalView_p2r9g_b11_00_002ec7c8_ptr *object_ptr;
  LocalView_p2r9g_b11_00_002ec7c8_ptr3 *item_ptr;
  LocalView_p2r9g_b11_00_002ec7c8_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002ec7c8_ptr3 *record_ptr;
  s32 users;
  u32 word;
  object_ptr = (void *) fn_sgxpsp_002ebd90(value, 0);
  if (object_ptr != 0)
  {
    FUN_002e7808();
    object_ptr->s32_38 = 1;
    FUN_002e782c();
    users = (s32) gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr3, object_ptr->ptr_3c));
    while (0 < users)
    {
      sceKernelDelayThread_00476988(10000);
      users = (s32) gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr3, object_ptr->ptr_3c));
    }

    if ((value2 != 0) && (0 < object_ptr->s32_24))
    {
      word = object_ptr->s32_8;
      while (sceKernelWaitEventFlag_00476a10(gen_data_0053e00c, 1 << (word & 0x1f), 0x20, 0, 0), 0 < object_ptr->s32_24)
      {
        word = object_ptr->s32_8;
      }

    }
    sceKernelWaitSema_00476a20(gen_data_0053e008, 1, 0);
    FUN_5ca4_002d45c8(object_ptr->s32_18);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr, object_ptr->ptr_0);
    object_ptr->u8_10 = 0;
    object_ptr->u16_14 = 0;
    object_ptr->u16_16 = 0;
    object_ptr->s32_18 = 0;
    object_ptr->s32_1c = 0;
    object_ptr->s32_20 = 0;
    object_ptr->s32_24 = 0;
    object_ptr->s32_28 = 0;
    object_ptr->s32_2c = 0;
    object_ptr->s32_c = 0;
    if (((void *) record_ptr) != object_ptr)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr, object_ptr->ptr_4));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr, object_ptr->ptr_4);
      GT_STORE_P(object_ptr->ptr_4 , (void *) object_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      GT_STORE_P(object_ptr->ptr_0 , (void *) object_ptr);
    }
    item_ptr = GT_LOAD_P(void, gen_ptr_0053e028);
    GT_STORE_P(object_ptr->ptr_4 , (void *) gen_arru8_0053e028);
    GT_STORE_P(item_ptr->ptr_4 , (void *) object_ptr);
    GT_STORE_P(object_ptr->ptr_0 , (void *) item_ptr);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002ec7c8_ptr, object_ptr->ptr_4)->ptr_0 , (void *) object_ptr);
    return sceKernelSignalSema_00476a08(gen_data_0053e008, 1);
  }
  return object_ptr;
}
