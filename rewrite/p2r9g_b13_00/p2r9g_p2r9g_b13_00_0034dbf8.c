/* GT PSP EBOOT 0x0034dbf8 - leaf helper */
#include "p2r9g_b13_00.h"
u32 p2r9g_p2r9g_b13_00_0034dbf8(Arg0Object_0086e8 *value)
{
  u8 word;
  u32 data_word;
  s8 state;
  LocalView_p2r9g_b13_00_0034dbf8_tmp2 *object_ptr;
  s8 status;
  LocalView_p2r9g_b13_00_0034dbf8_tmp3 *item_ptr;
  void *aux_ptr;
  void *temp_ptr;
  void *call_ptr;
  temp_ptr = ((void *) value) + 0x20;
  FUN_00332018(temp_ptr, 0, 0x800);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
  FUN_8369_00375a88(temp_ptr, &object_ptr->s8_8, object_ptr->u32_c);
  item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
  value->u32_1c = 0;
  state = '\0';
  if (object_ptr->s8_10 != '\0')
  {
    state = object_ptr->s8_8;
  }
  data_word = 2;
  if (state == '/')
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
  }
  else
  {
    data_word = 1;
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
  }
  value->u32_18 = data_word;
  word = 0;
  call_ptr = 0;
  state = '\0';
  do
  {
    aux_ptr = item_ptr;
    item_ptr = (void *) FUN_0034df38(object_ptr);
    if (item_ptr == 0)
    {
      return 0;
    }
    status = '\0';
    if (item_ptr->s8_c != '\0')
    {
      status = item_ptr->s8_4;
    }
    if (status == '\"')
    {
      word = (u8) (word ^ 1);
    }
    if (status == '>')
    {
      if (!word)
      {
        if (state == '/')
        {
          aux_ptr = ((u8 *) aux_ptr) + (-1);
          value->u32_18 = 3;
          *(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) call_ptr))) = 0;
          data_word = value->u32_18;
        }
        else
        {
          data_word = value->u32_18;
        }
        GT_STORE_P(value->ptr_1c , (void *) aux_ptr);
        return data_word;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
    }
    FUN_8369_fix3a80f2_00375a88(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) aux_ptr)), ((void *) item_ptr) + 8, item_ptr->u32_c);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_0034dbf8_tmp2, value->ptr_c20);
    item_ptr = (LocalView_p2r9g_b13_00_0034dbf8_tmp3 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) aux_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, object_ptr->voidptr_c)))));
    call_ptr = aux_ptr;
    state = status;
  }
  while (1);
}
