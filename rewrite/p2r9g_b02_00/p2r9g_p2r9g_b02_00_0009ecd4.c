/* GT PSP EBOOT 0x0009ecd4 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_0009ecd4(Arg0Object_bd47cf *value, s32 value2)
{
  void *aux_ptr;
  LocalView_p2r9g_b02_00_0009ecd4_tmp2 *object_ptr;
  LocalView_p2r9g_b02_00_0009ecd4_ptr *item_ptr;
  void *temp_ptr;
  s32 offset;
  s32 *call_ptr;
  s32 delta;
  value->s32_14 = value2;
  value->u32_1c = 0;
  if (value->s32_4c == 0)
  {
    aux_ptr = (void *) FUN_0036061c(value2 * 0x690);
    GT_STORE_P(value->ptr_4c , (void *) aux_ptr);
  }
  if (GT_LOAD_P(u8, value->ptr_8) == 0)
  {
    offset = value->s32_14;
    object_ptr = (void *) FUN_0036061c((offset * 0x430) + 0x10);
    object_ptr->s32_c = offset;
    if (offset != 0)
    {
      delta = 0;
      temp_ptr = ((void *) object_ptr) + 0x10;
      do
      {
        delta = delta + 1;
        FUN_000a0d18(temp_ptr);
        temp_ptr = ((u8 *) temp_ptr) + 0x430;
      }
      while (offset != delta);
    }
    GT_STORE_P(value->ptr_8 , (void *) (((void *) object_ptr) + 0x10));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_60);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_60);
  }
  if (object_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_14);
    item_ptr = (void *) FUN_0036061c((((s32) ((__INTPTR_TYPE__) object_ptr)) * 0x14) + 4);
    GT_STORE_P(item_ptr->ptr_0 , (Vtable_0009ecd4_ptr *) object_ptr);
    if (object_ptr != 0)
    {
      offset = 0;
      call_ptr = ((void *) item_ptr) + 4;
      do
      {
        offset = offset + 1;
        FUN_00127f64(call_ptr);
        call_ptr = (s32 *) (((u8 *) call_ptr) + 20);
      }
      while (((u32) offset) != ((u32) ((__UINTPTR_TYPE__) object_ptr)));
    }
    GT_STORE_P(value->ptr_60 , (void *) (((void *) item_ptr) + 4));
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_20);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_20);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0036061c(value->s32_14 << 2);
    GT_STORE_P(value->ptr_20 , (void *) aux_ptr);
    if (0 < value->s32_14)
    {
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_20);
      while (1)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (offset * 4));
        offset = offset + 1;
        *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) object_ptr)))) = 0;
        if (value->s32_14 <= offset)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_20);
      }

    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_c);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_c);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0036061c(value->u32_14);
    GT_STORE_P(value->ptr_c , (void *) aux_ptr);
    if (0 < value->s32_14)
    {
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_c);
      while (1)
      {
        *((u8 *) (((void *) object_ptr) + offset)) = 0;
        offset = offset + 1;
        if (value->s32_14 <= offset)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_c);
      }

    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_10);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_10);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0036061c(value->s32_14 << 1);
    GT_STORE_P(value->ptr_10 , (void *) aux_ptr);
    if (0 < value->s32_14)
    {
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_10);
      while (1)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (offset * 2));
        offset = offset + 1;
        *((u16 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) object_ptr)))) = 0xffff;
        if (value->s32_14 <= offset)
          break;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_10);
      }

    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_44);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_44);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0035e344(8);
    FUN_000abaf0(aux_ptr);
    GT_STORE_P(value->ptr_44 , (void *) aux_ptr);
    value->u8_40 = 1;
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_50);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_50);
  }
  if (object_ptr == 0)
  {
    item_ptr = (void *) FUN_0035e344(0x24);
    FUN_000aba88(item_ptr);
    GT_STORE_P(value->ptr_50 , (void *) ((void *) item_ptr));
    GT_LOAD_FN(Vcall_0009ecd4_1, GT_LOAD_P(Vtable_0009ecd4_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr, value->u32_14);
    FUN_000ab2a4(value->u32_50, gen_code_0009d444, value);
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_3c);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, value->voidptr_3c);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0035e344(0x10);
    FUN_0009ebf8(aux_ptr, value->u32_14);
    GT_STORE_P(value->ptr_3c , (void *) aux_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_54);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_54);
  }
  if (object_ptr == 0)
  {
    aux_ptr = (void *) FUN_0035e344(0x3ec);
    FUN_00148cc4(aux_ptr);
    GT_STORE_P(value->ptr_54 , (void *) aux_ptr);
    FUN_00148d28(aux_ptr, value->u32_14);
    GT_LOAD_P(LocalView_p2r9g_b02_00_0009ecd4_tmp2, value->ptr_54)->u32_1c = value->u32_3c;
  }
  return;
}
