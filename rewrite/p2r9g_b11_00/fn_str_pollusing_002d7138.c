/* GT PSP EBOOT 0x002d7138 - leaf helper */
#include "p2r9g_b11_00.h"
u32 fn_str_pollusing_002d7138(u32 value)
{
  LocalView_p2r9g_b11_00_002d7138_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002d7138_tmp2 *item_ptr;
  u32 word;
  s32 offset;
  LocalView_p2r9g_b11_00_002d7138_tmp5 *node_ptr;
  s32 delta;
  item_ptr = (void *) fn_sgxbmg_78d2_002d5e74(value, gen_str_0048cd30);
  word = 0;
  if (item_ptr != 0)
  {
    offset = item_ptr->s32_20;
    delta = item_ptr->s32_1c;
    FUN_002e7808();
    object_ptr = 0;
    if ((-1) < (*((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_0053c604)) + 8))))
    {
      object_ptr = GT_LOAD_P(void, gen_ptr_0053c604);
    }
    while (object_ptr != 0)
    {
      if (((void *) item_ptr) == object_ptr)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7138_tmp5, object_ptr->ptr_4);
      }
      else
        if (((s32) item_ptr->s16_12) == object_ptr->s32_8)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7138_tmp5, object_ptr->ptr_4);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7138_tmp5, object_ptr->ptr_1c);
        if (((((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr)))) < ((s32) (((u32) delta)))) || (((s32) ((delta + offset))) <= ((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr)))))) && ((((s32) (((u32) delta))) < ((s32) (((u32) ((__UINTPTR_TYPE__) node_ptr))))) || (((s32) (((u32) ((__UINTPTR_TYPE__) (((void *) node_ptr) + object_ptr->s32_20))))) <= ((s32) (((u32) delta))))))
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7138_tmp5, object_ptr->ptr_4);
        }
        else
        {
          if (object_ptr->s8_17 != '\0')
          {
            word = 0;
            if (object_ptr != 0)
              goto label_1;
            break;
          }
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002d7138_tmp5, object_ptr->ptr_4);
        }
      }
      object_ptr = 0;
      if ((-1) < node_ptr->s32_8)
      {
        object_ptr = (void *) node_ptr;
      }
    }

    word = 1;
    item_ptr->u8_17 = 1;
    label_1:
    FUN_f5f9_002e782c();

  }
  return word;
}
