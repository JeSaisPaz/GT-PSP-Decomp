/* GT PSP EBOOT 0x002defe8 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002defe8(u32 value)
{
  LocalView_p2r9g_b11_00_002defe8_ptr3 *object_ptr;
  LocalView_p2r9g_b11_00_002defe8_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002defe8_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002defe8_ptr3 *record_ptr;
  item_ptr = (void *) fn_sgxseq_002dec98(value, 0);
  if (item_ptr != 0)
  {
    FUN_002dfbe8(value, gen_arru32_004dbc6c);
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002defe8_ptr, item_ptr->ptr_0);
    item_ptr->s32_c = 0;
    if (((void *) record_ptr) != item_ptr)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002defe8_ptr, item_ptr->ptr_4));
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002defe8_ptr, item_ptr->ptr_4);
      GT_STORE_P(item_ptr->ptr_4 , (void *) item_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) item_ptr);
    }
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c944);
    GT_STORE_P(item_ptr->ptr_4 , (void *) gen_arru8_0053c944);
    GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
    GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002defe8_ptr, item_ptr->ptr_4)->ptr_0 , (void *) item_ptr);
  }
  return;
}
