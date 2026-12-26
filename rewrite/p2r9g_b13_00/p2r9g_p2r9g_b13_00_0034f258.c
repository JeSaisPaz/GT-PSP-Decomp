/* GT PSP EBOOT 0x0034f258 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_0034f258(Arg0Object_74daae *object, s32 *object2, void *value3, s32 value4, void *value5, s32 value6)
{
  u8 state;
  u8 word;
  void *aux_ptr;
  LocalView_p2r9g_b13_00_0034f258_ptr *object_ptr;
  u32 value;
  void *temp_ptr;
  LocalView_p2r9g_b13_00_0034f258_ptr2 *item_ptr;
  s32 offset;
  void *call_ptr;
  void *cursor;
  call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
  if (call_ptr == 0)
  {
    return;
  }
  word = 0;
  offset = 0;
  cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  do
  {
    object_ptr = cursor + (offset * 8);
    state = (u8) object_ptr->u32_0;
    item_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (object_ptr->u32_0 >> 8));
    if (state == 2)
    {
      if (object2 != 0)
      {
        if (value5 == 0)
        {
          if ((*object2) != 0)
          {
            call_ptr = (void *) FUN_0034f1fc(*object2, object_ptr->u32_4);
            GT_STORE_P(item_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff) | 0xa000000)));
            GT_STORE_P(item_ptr->voidptr_0 , (void *) ((__INTPTR_TYPE__) (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000)));
            call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
          }
        }
        else
        {
          call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (value5 + (object_ptr->u32_4 * value6))));
          GT_STORE_P(item_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff) | 0xa000000)));
          GT_STORE_P(item_ptr->voidptr_0 , (void *) ((__INTPTR_TYPE__) (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000)));
          call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
        }
      }
    }
    else
      if (state < 3)
    {
      if (state == 0)
      {
        call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
        value = 0x1000000;
        label_1:
        call_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) call_ptr));

        GT_STORE_P(item_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) (value | (((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff))));
        GT_STORE_P(item_ptr->voidptr_0 , (void *) ((__INTPTR_TYPE__) (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000)));
        call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
      }
      else
        if ((state == 1) && (value3 != 0))
      {
        call_ptr = value3 + (value4 * object_ptr->u32_4);
        GT_STORE_P(item_ptr->voidptr_4 , (void *) ((__INTPTR_TYPE__) ((((u32) ((__UINTPTR_TYPE__) call_ptr)) & 0xffffff) | 0xa000000)));
        GT_STORE_P(item_ptr->voidptr_0 , (void *) ((__INTPTR_TYPE__) (((((u32) ((__UINTPTR_TYPE__) call_ptr)) >> 0x18) << 0x10) | 0x10000000)));
        call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
      }
    }
    else
      if (state == 0x80)
    {
      if (value3 != 0)
      {
        if (((*((u32 *) ((value3 + (object_ptr->u32_4 * value4)) + 0x18))) & 2) == 0)
        {
          label_2:
          if (word)
          {
            /* BASE and CALL of the display list there: the address is relocated, so no literal */
            item_ptr->u32_4 = (gt_u32_from_ptr(&gen_data_004dcda8) & 0xffffff) | 0xa000000;
            word = 0;
            item_ptr->u32_0 = ((gt_u32_from_ptr(&gen_data_004dcda8) >> 0x18) << 0x10) | 0x10000000;
            call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
          }
          else
          {
            item_ptr->u32_4 = 0;
            item_ptr->u32_0 = 0;
            call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
          }

        }
        else
          if (word)
        {
          item_ptr->u32_4 = 0;
          word = 1;
          item_ptr->u32_0 = 0;
          call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
        }
        else
        {
          item_ptr->u32_4 = (gt_u32_from_ptr(&gen_data_004dcdb8) & 0xffffff) | 0xa000000;
          word = 1;
          item_ptr->u32_0 = ((gt_u32_from_ptr(&gen_data_004dcdb8) >> 0x18) << 0x10) | 0x10000000;
          call_ptr = (void *) ((__INTPTR_TYPE__) ((u32) object->u16_c));
        }
      }
    }
    else
      if (state == 0x81)
    {
      if (value3 != 0)
        goto label_2;
    }
    else
      if (state == 3)
    {
      call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_4);
      value = 0x9000000;
      goto label_1;
    }
    offset = offset + 1;
    if (((s32) ((__INTPTR_TYPE__) call_ptr)) <= offset)
    {
      return;
    }
    cursor = (void *) GT_LOAD_P(void, object->voidptr_4);
  }
  while (1);
}
