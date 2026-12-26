/* GT PSP EBOOT 0x003aa6ac - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003aa6ac(VtableObject_p2r6_b14_01_004be6b4 *object)
{
  VtableObject_p2r6_b14_01_004beddc *object_ptr;
  u32 *aux_ptr;
  VtableObject_p2r6_b14_01_004beddc *item_ptr;
  u32 *temp_ptr;
  s32 offset;
  temp_ptr = ((void *) object) + 0x114;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004becb8);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004beddc);
  if ((temp_ptr != 0) && ((aux_ptr = ((void *) object) + 0x144, temp_ptr != aux_ptr)))
  {
    item_ptr = ((void *) object) + 0x138;
    offset = 4;
    object_ptr = (void *) GT_LOAD_P(Vtable_003aa598_ptr3, item_ptr->ptr_0);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-12));
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + (-12);
      GT_LOAD_FN(Vcall_003aa598_1, ((Vtable_003aa598_ptr3 *) object_ptr)->ptr_0)(aux_ptr);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(Vtable_003aa598_ptr3, item_ptr->ptr_0);
    }

  }
  if ((((void *) object) != ((u32 *) 0xffffff5c)) && ((((void *) object) + 0xa4) != temp_ptr))
  {
    object_ptr = ((void *) object) + 0xf8;
    offset = 4;
    aux_ptr = (void *) GT_LOAD_P(Vtable_003aa598_ptr3, object_ptr->ptr_0);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-28));
      offset = offset + (-1);
      object_ptr = (VtableObject_p2r6_b14_01_004beddc *) (((u8 *) object_ptr) + (-28));
      GT_LOAD_FN(Vcall_003aa598_1, ((Vtable_003aa598_ptr3 *) aux_ptr)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      aux_ptr = (void *) GT_LOAD_P(Vtable_003aa598_ptr3, object_ptr->ptr_0);
    }

  }
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004bd6a0);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  FUN_00360654(object);
}
