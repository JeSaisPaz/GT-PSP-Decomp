/* GT PSP EBOOT 0x002e2b34 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002e2b34(u32 value)
{
  LocalView_p2r9g_b11_00_002e2b34_ptr3 *object_ptr;
  LocalView_p2r9g_b11_00_002e2b34_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002e2b34_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002e2b34_ptr3 *record_ptr;
  item_ptr = (void *) fn_sgxport_002e255c(value, 0);
  if (item_ptr != 0)
  {
    FUN_002e45e8(value, gen_arru32_004dbdb8);
    FUN_002e2e4c(((void *) item_ptr) + 0x28);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e2b34_ptr, item_ptr->ptr_0);
    item_ptr->s32_c = 0;
    if (((void *) record_ptr) != item_ptr)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e2b34_ptr, item_ptr->ptr_4));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e2b34_ptr, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (void *) item_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) item_ptr);
    }
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c98c);
    GT_STORE_P(item_ptr->ptr_4 , (void *) gen_arru8_0053c98c);
    GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
    GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002e2b34_ptr, item_ptr->ptr_4)->ptr_0 , (void *) item_ptr);
  }
  return;
}
