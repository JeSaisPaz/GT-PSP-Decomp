/* GT PSP EBOOT 0x002e340c - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002e340c(Arg0Object_214f28 *object)
{
  s16 state;
  s8 status;
  LocalView_p2r9s_b11_00_002e340c_ptr *object_ptr;
  LocalView_p2r9s_b11_00_002e340c_ptr2 *item_ptr;
  LocalView_p2r9s_b11_00_002e340c_tmp *node_ptr;
  node_ptr = 0;
  FUN_002e2e4c(((void *) object) + 0x14);
  status = (s8) object->u8_36;
  if (status < '\x01')
  {
    state = (s16) object->s32_34;
  }
  else
  {
    item_ptr = ((void *) object) + 0x30;
    do
    {
      node_ptr = ((void *) node_ptr) + 1;
      if ((-1) < ((s16) item_ptr->s32_8))
      {
        FUN_002eb874((s32) ((s16) item_ptr->s32_8), 3, 0, 0);
        FUN_002eb1a8((s32) ((s16) item_ptr->s32_8));
        status = (s8) object->u8_36;
      }
      item_ptr = (LocalView_p2r9s_b11_00_002e340c_ptr2 *) (((u8 *) item_ptr) + 2);
    }
    while (((s32) (__INTPTR_TYPE__) node_ptr) < ((s32) (__INTPTR_TYPE__) status));
    state = (s16) object->s32_34;
  }
  if (state < 0)
  {
    item_ptr = (void *) GT_LOAD_P(Arg0Object_214f28, object->ptr_0);
  }
  else
  {
    FUN_af41_002d8230(state);
    item_ptr = (void *) GT_LOAD_P(Arg0Object_214f28, object->ptr_0);
  }
  object->s32_c = 0;
  if (((void *) item_ptr) != object)
  {
    GT_STORE_P(item_ptr->ptr_4 , (void *) GT_LOAD_P(Arg0Object_214f28, object->ptr_4));
    object_ptr = (void *) GT_LOAD_P(Arg0Object_214f28, object->ptr_4);
    GT_STORE_P(object->ptr_4 , (void *) object);
    GT_STORE_P(object_ptr->ptr_0 , (void *) item_ptr);
    GT_STORE_P(object->ptr_0 , (void *) object);
  }
  node_ptr = GT_LOAD_P(void, gen_ptr_0053c9a4);
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_0053c9a4);
  GT_STORE_P(node_ptr->ptr_4 , (void *) object);
  GT_STORE_P(object->ptr_0 , (void *) node_ptr);
  GT_STORE_P(GT_LOAD_P(Arg0Object_214f28, object->ptr_4)->ptr_0 , (void *) object);
  return;
}
