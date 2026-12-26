/* GT PSP EBOOT 0x003310c8 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_003310c8(Arg0Object_bba67c *value, Arg1Object_afb185 *object2, s32 value3)
{
  s32 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b12_00_003310c8_ptr2 *object_ptr;
  LocalView_p2r9g_b12_00_003310c8_tmp2 *item_ptr;
  void *call_ptr;
  while (1)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003310c8_tmp2, object2->ptr_c);
    call_ptr = (u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) item_ptr))) - value3)) + (-1)));
    if (0 < ((s32) ((__INTPTR_TYPE__) call_ptr)))
    {
      object_ptr = (LocalView_p2r9g_b12_00_003310c8_ptr2 *) (((u8 *) (((void *) object2) + ((value3 * 3) * 4))) + 16);
      do
      {
        aux_ptr = &object_ptr->s32_c;
        object_ptr->s32_4 = object_ptr->s32_10;
        object_ptr->s32_8 = object_ptr->s32_14;
        object_ptr->s32_0 = object_ptr->s32_c;
        object_ptr = (void *) aux_ptr;
      }
      while (((void *) ((((u8 *) (((void *) object2) + ((value3 * 3) * 4))) + 16) + ((((s32) ((__INTPTR_TYPE__) call_ptr)) * 3) * 4))) != aux_ptr);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003310c8_ptr2, object2->ptr_4);
    value3 = 0;
    if (object_ptr == 0)
      break;
    call_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003310c8_tmp2, object_ptr->ptr_18);
    object2->s32_ff4 = object_ptr->s32_10;
    GT_STORE_P(object2->ptr_ffc , (void *) item_ptr);
    GT_STORE_P(object2->ptr_ff8 , (void *) call_ptr);
    object2 = (void *) object_ptr;
  }

  item_ptr = ((void *) item_ptr) + (-1);
  GT_STORE_P(object2->ptr_c , (void *) item_ptr);
  if (item_ptr != 0)
  {
    return;
  }
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003310c8_tmp2, object2->ptr_0);
  if (item_ptr == 0)
  {
    value->u32_168 = 0;
  }
  else
  {
    item_ptr->u32_4 = 0;
  }
  GT_STORE_P(value->ptr_16c , (void *) item_ptr);
  SysMemUserForUser_0x50f61d8a_00476938(object2->s32_8);
  return;
}
