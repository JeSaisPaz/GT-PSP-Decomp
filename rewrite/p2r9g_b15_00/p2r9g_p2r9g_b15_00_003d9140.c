/* GT PSP EBOOT 0x003d9140 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d9140(Arg0Object_5b1c50 *object)
{
  LocalView_p2r9g_b15_00_003d9140_ptr *object_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b15_00_003d9140_ptr4 *item_ptr;
  s32 offset;
  u8 *object_bytes = (u8 *) object;
  aux_ptr = ((void *) object) + 0x148;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1ee0);
  if ((aux_ptr != 0) && ((temp_ptr = ((void *) object) + 0x1cc, aux_ptr != temp_ptr)))
  {
    item_ptr = ((void *) object) + 0x1a0;
    offset = 3;
    object_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr4, item_ptr->ptr_0);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-44));
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + (-44);
      GT_LOAD_FN(Vcall_003d9140_1, ((Vtable_003d9140_ptr4 *) object_ptr)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr4, item_ptr->ptr_0);
    }

  }
  temp_ptr = ((void *) object) + 0xc4;
  if ((temp_ptr != 0) && (temp_ptr != aux_ptr))
  {
    item_ptr = ((void *) object) + 0x11c;
    offset = 3;
    object_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr4, item_ptr->ptr_0);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-44));
      offset = offset + (-1);
      item_ptr = (LocalView_p2r9g_b15_00_003d9140_ptr4 *) (((u8 *) item_ptr) + (-44));
      GT_LOAD_FN(Vcall_003d9140_1, ((Vtable_003d9140_ptr4 *) object_ptr)->ptr_0)(aux_ptr);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr4, item_ptr->ptr_0);
    }

  }
  if ((((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xffffffc0))) && (((void *) (object_bytes + 64)) != temp_ptr))
  {
    object_ptr = (LocalView_p2r9g_b15_00_003d9140_ptr *) (object_bytes + 152);
    offset = 3;
    aux_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr, object_ptr->ptr_0);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-44));
      offset = offset + (-1);
      object_ptr = (LocalView_p2r9g_b15_00_003d9140_ptr *) (((u8 *) object_ptr) + (-44));
      GT_LOAD_FN(Vcall_003d9140_1, ((Vtable_003d9140_ptr *) aux_ptr)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      aux_ptr = (void *) GT_LOAD_P(Vtable_003d9140_ptr, object_ptr->ptr_0);
    }

  }
  FUN_00121f98(object);
  FUN_00360654(object);
  return;
}
