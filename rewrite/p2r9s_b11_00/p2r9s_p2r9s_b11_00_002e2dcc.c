/* GT PSP EBOOT 0x002e2dcc - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002e2dcc(Arg0Object_124100 *object)
{
  LocalView_p2r9s_b11_00_002e2dcc_ptr2 *object_ptr;
  LocalView_p2r9s_b11_00_002e2dcc_ptr *item_ptr;
  LocalView_p2r9s_b11_00_002e2dcc_ptr2 *node_ptr;
  if (object->s32_10 == 0)
  {
    node_ptr = (void *) GT_LOAD_P(Arg0Object_124100, object->ptr_0);
  }
  else
  {
    FUN_002e2920(GT_LOAD_P(void, object->voidptr_10), (s32) ((s16) object->s32_14), (s32) object->s16_16);
    node_ptr = (void *) GT_LOAD_P(Arg0Object_124100, object->ptr_0);
  }
  if (((void *) node_ptr) != object)
  {
    GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(Arg0Object_124100, object->ptr_4));
    item_ptr = (void *) GT_LOAD_P(Arg0Object_124100, object->ptr_4);
    GT_STORE_P(object->ptr_4 , (void *) object);
    GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
    GT_STORE_P(object->ptr_0 , (void *) object);
  }
  object_ptr = GT_LOAD_P(void, gen_ptr_0053c9bc);
  GT_STORE_P(object->ptr_4 , (void *) gen_arru8_0053c9bc);
  GT_STORE_P(object_ptr->ptr_4 , (void *) object);
  GT_STORE_P(object->ptr_0 , (void *) object_ptr);
  GT_STORE_P(GT_LOAD_P(Arg0Object_124100, object->ptr_4)->ptr_0 , (void *) object);
  return;
}
