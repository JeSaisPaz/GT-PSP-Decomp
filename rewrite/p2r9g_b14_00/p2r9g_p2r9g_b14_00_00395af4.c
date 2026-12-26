/* GT PSP EBOOT 0x00395af4 - leaf helper */
#include "p2r9g_b14_00.h"
void p2r9g_p2r9g_b14_00_00395af4(Arg0Object_5b1c50 *object)
{
  Frame_00395af4 frame;
  s32 offset;
  LocalView_p2r9g_b14_00_00395af4_ptr *object_ptr;
  u32 *cursor;
  u32 *aux_ptr;
  u32 *temp_ptr;
  temp_ptr = ((void *) object) + 0x14;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bbd38);
  cursor = ((void *) object) + 0x24;
  if (temp_ptr != 0)
  {
    while (aux_ptr = (u32 *) (((u8 *) cursor) + (-8)), cursor != temp_ptr)
    {
      object_ptr = (LocalView_p2r9g_b14_00_00395af4_ptr *) ((__INTPTR_TYPE__) cursor[-1]);
      cursor = aux_ptr;
      if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
      {
        GT_LOAD_FN(Vcall_00395af4_1, GT_LOAD_P(Vtable_00395af4_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_00395af4_1, GT_LOAD_P(Vtable_00395af4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
    }

  }
  if (((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xfffffff4)))
  {
    while (temp_ptr != (((void *) object) + 0xc))
    {
      object_ptr = (LocalView_p2r9g_b14_00_00395af4_ptr *) (((u8 *) temp_ptr) + (-4));
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-4));
      cursor = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (-0xc));
      if ((cursor != gen_arru32_00571298) && ((offset = FUN_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (-4)), 0xffffffff), offset < 1)))
      {
        thunk_FUN_182d_00331254(cursor, frame.slot_30);
      }
    }

  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bbb70);
  FUN_00360654(object);
  return;
}
