/* GT PSP EBOOT 0x003018a0 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_003018a0(float value, Arg1Object_606fec *object2, Arg2Object_5fc21e *object3)
{
  u32 *aux_ptr;
  s16 word;
  u32 *temp_ptr;
  LocalView_p2r9g_b12_00_003018a0_tmp *object_ptr;
  u8 *cursor;
  LocalView_p2r9g_b12_00_003018a0_ptr3 *item_ptr;
  s16 *call_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003018a0_ptr3, object2->ptr_24);
  call_ptr = ((s16 *) item_ptr) + object2->s32_34;
  cursor = (void *) GT_LOAD_P(void, object2->voidptr_c);
  for (; ((void *) item_ptr) != call_ptr; item_ptr = (void *) (&item_ptr->s16_2))
  {
    object_ptr = (LocalView_p2r9g_b12_00_003018a0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003018a0_tmp, object3->ptr_0)) + (item_ptr->s16_0 * 0xf0));
    FUN_002fac54(value, object_ptr, cursor, cursor + 0xc);
    cursor = cursor + 0x18;
    object_ptr->u16_e4 = 0xffff;
  }

  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003018a0_ptr3, object2->ptr_18);
  call_ptr = ((void *) item_ptr) + ((object2->s32_38 * 2) * 2);
  cursor = (void *) GT_LOAD_P(void, object2->voidptr_0);
  if (((void *) item_ptr) != call_ptr)
  {
    word = item_ptr->s16_0;
    while (1)
    {
      temp_ptr = (void *) ((((u8 *) GT_LOAD_P(void, object3->voidptr_60)) + (word * 0x54)) + 0x34);
      if (0 < item_ptr->s16_2)
      {
        object_ptr = 0;
        do
        {
          aux_ptr = (void *) (cursor + 0x60);
          object_ptr = ((void *) object_ptr) + 1;
          cursor = cursor + 0x70;
          *temp_ptr = *aux_ptr;
          temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        }
        while (((s32) (__INTPTR_TYPE__) object_ptr) < ((s32) *(s16 *) (void *) (((u8 *) item_ptr) + 0x2)));
      }
      item_ptr = ((void *) item_ptr) + 4;
      if (((void *) call_ptr) == item_ptr)
        break;
      word = item_ptr->s16_0;
    }

  }
  return;
}
