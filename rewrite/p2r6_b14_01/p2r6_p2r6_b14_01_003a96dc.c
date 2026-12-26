/* GT PSP EBOOT 0x003a96dc - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003a96dc(VtableObject_p2r6_b14_01_004be6b4 *object)
{
  u8 *object_bytes = (u8 *) object;
  VtableObject_p2r6_b14_01_004be6b4 *object_ptr;
  VtableObject_p2r6_b14_01_004be6b4 *item_ptr;
  u32 *aux_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be460);
  GT_STORE_P(object->ptr_3698 , (void *) gen_tbl_004be590);
  GT_STORE_P(object->ptr_369c , (void *) gen_tbl_004be6b4);
  if ((((void *) object) != ((u32 *) ((s32) 0xffffc8e0))) && ((aux_ptr = ((void *) object) + 0x3770, (((void *) object) + 0x3720) != aux_ptr)))
  {
    item_ptr = ((void *) object) + 0x375c;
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
  aux_ptr = ((void *) object) + 0x3720;
  if ((((void *) object) != ((u32 *) 0xffffc950)) && ((object_ptr = ((void *) object) + 0x3704, ((void *) (object_bytes + 14000)) != aux_ptr)))
  {
    offset = 4;
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-28));
      offset = offset + (-1);
      object_ptr = (VtableObject_p2r6_b14_01_004be6b4 *) (((u8 *) object_ptr) + (-28));
      GT_LOAD_FN(Vcall_003a99b4_1, ((Vtable_003a99b4_ptr3 *) item_ptr)->ptr_0)(aux_ptr);
      if (offset == 0)
        break;
      item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }
  GT_STORE_P(object->ptr_3698 , (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_369c , (void *) gen_tbl_004bd6a0);
  FUN_0009a9f4((VtableObject_p2r6_b14_01_004be6b4 *) (object_bytes + 4));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be4f0);
  FUN_00360654(object);
  return;
}
