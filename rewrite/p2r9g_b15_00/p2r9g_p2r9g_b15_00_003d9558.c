/* GT PSP EBOOT 0x003d9558 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d9558(Arg0Object_3b1fc7 *object)
{
  LocalView_p2r9g_b15_00_003d9558_ptr *object_ptr;
  u32 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b15_00_003d9558_ptr4 *item_ptr;
  s32 offset;
  temp_ptr = ((void *) object) + 0x264;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1fc0);
  if ((temp_ptr != 0) && ((aux_ptr = ((void *) object) + 0x2e8, temp_ptr != aux_ptr)))
  {
    item_ptr = ((void *) object) + 0x2bc;
    offset = 3;
    object_ptr = (void *) GT_LOAD_P(Vtable_003d9558_ptr4, item_ptr->ptr_0);
    while (1)
    {
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + (-44));
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + (-44);
      GT_LOAD_FN(Vcall_003d9558_1, ((Vtable_003d9558_ptr4 *) object_ptr)->ptr_0)(aux_ptr);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(Vtable_003d9558_ptr4, item_ptr->ptr_0);
    }

  }
  if ((((void *) object) != ((u32 *) ((__INTPTR_TYPE__) ((s32) 0xfffffe20)))) && ((((void *) object) + 0x1e0) != temp_ptr))
  {
    object_ptr = ((void *) object) + 0x238;
    offset = 3;
    aux_ptr = (void *) GT_LOAD_P(Vtable_003d9558_ptr, object_ptr->ptr_0);
    while (1)
    {
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + (-44));
      offset = offset + (-1);
      object_ptr = (LocalView_p2r9g_b15_00_003d9558_ptr *) (((u8 *) object_ptr) + (-44));
      GT_LOAD_FN(Vcall_003d9558_1, ((Vtable_003d9558_ptr *) aux_ptr)->ptr_0)(temp_ptr);
      if (offset == 0)
        break;
      aux_ptr = (void *) GT_LOAD_P(Vtable_003d9558_ptr, object_ptr->ptr_0);
    }

  }
  GT_STORE_P(object->ptr_10 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_1a0 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_174 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_144 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_118 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_ec , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_c0 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_94 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_68 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_3c , (void *) gen_tbl_004c2130);
  FUN_00121f98(object);
  FUN_00360654(object);
  return;
}
