/* GT PSP EBOOT 0x003a99b4 - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003a99b4(VtableObject_p2r6_b14_01_004be6b4 *object)
{
  VtableObject_p2r6_b14_01_004be6b4 *object_ptr;
  u32 *aux_ptr;
  VtableObject_p2r6_b14_01_004be6b4 *item_ptr;
  u32 *temp_ptr;
  s32 offset;
  temp_ptr = ((void *) object) + 0x88;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be590);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004be6b4);
  if ((temp_ptr != 0) && ((aux_ptr = ((void *) object) + 0xd8, temp_ptr != aux_ptr)))
  {
    item_ptr = ((void *) object) + 0xc4;
    offset = 4;
    object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-20));
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + (-20);
      GT_LOAD_FN(Vcall_003a99b4_1, ((Vtable_003a99b4_ptr3 *) object_ptr)->ptr_0)(aux_ptr);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }

  }
  if ((((void *) object) != ((u32 *) ((s32) 0xffffffe8))) && ((((void *) object) + 0x18) != temp_ptr))
  {
    object_ptr = ((void *) object) + 0x6c;
    offset = 4;
    aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-28));
      offset = offset + (-1);
      object_ptr = (VtableObject_p2r6_b14_01_004be6b4 *) (((u8 *) object_ptr) + (-28));
      GT_LOAD_FN(Vcall_003a99b4_1, ((Vtable_003a99b4_ptr3 *) aux_ptr)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      aux_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004bd6a0);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  FUN_00360654(object);
}
