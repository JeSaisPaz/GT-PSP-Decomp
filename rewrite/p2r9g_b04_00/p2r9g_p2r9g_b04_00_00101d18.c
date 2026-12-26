/* GT PSP EBOOT 0x00101d18 - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00101d18(Arg0Object_849279 *value)
{
  LocalView_p2r9g_b04_00_00101d18_tmp *object_ptr;
  u32 word;
  void *cursor;
  LocalView_p2r9g_b04_00_00101d18_ptr *item_ptr;
  FUN_00101be0(GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48));
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
  if (object_ptr->s32_4 == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
  }
  else
  {
    FUN_002f58f0(object_ptr->s32_4, value->u32_58);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
  }
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  }
  else
  {
    FUN_70d5_002f58f0(cursor, value->u32_68);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  }
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_10);
  }
  else
  {
    FUN_70d5_002f58f0(cursor, value->u32_78);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_10);
  }
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
  }
  else
  {
    FUN_70d5_002f58f0(cursor, value->u32_88);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
  }
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_84);
  }
  else
  {
    FUN_70d5_002f58f0(cursor, value->u32_98);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_84);
  }
  if (cursor == 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_84);
  }
  else
  {
    FUN_002f371c(cursor, value->u32_b8);
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_tmp, value->ptr_48)->voidptr_84);
  }
  if ((((object_ptr == 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_00101d18_ptr, value->ptr_a8), item_ptr != 0))) && (item_ptr->s8_0 == 'D')) && (((item_ptr->s8_54 == 'D') && (item_ptr->s8_55 == 'X')) && ((item_ptr->s8_56 == 'T') && (item_ptr->s8_57 == '1'))))
  {
    item_ptr->s8_0 = 'd';
    object_ptr = (LocalView_p2r9g_b04_00_00101d18_tmp *) ((__INTPTR_TYPE__) (item_ptr->s32_c * item_ptr->s32_10));
    if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
    {
      object_ptr = ((void *) object_ptr) + 0xf;
    }
    item_ptr = ((void *) item_ptr) + 0x80;
    if (0 < (((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 4))
    {
      cursor = 0;
      do
      {
        word = item_ptr->u32_4;
        cursor = cursor + 1;
        item_ptr->u32_4 = item_ptr->u32_0;
        item_ptr->u32_0 = word;
        item_ptr = ((void *) item_ptr) + 8;
      }
      while ((((u32) ((__UINTPTR_TYPE__) object_ptr)) >> 4) != ((u32) ((__UINTPTR_TYPE__) cursor)));
    }
  }
  return;
}
