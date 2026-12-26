/* GT PSP EBOOT 0x002def08 - leaf helper */
#include "p2r9g_b11_00.h"
LocalView_p2r9g_b11_00_002def08_ptr3 *fn_sgxseq_002def08(s32 value)
{
  LocalView_p2r9g_b11_00_002def08_ptr *object_ptr;
  LocalView_p2r9g_b11_00_002def08_ptr3 *item_ptr;
  LocalView_p2r9g_b11_00_002def08_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002def08_ptr3 *record_ptr;
  node_ptr = 0;
  if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c948))[2])
  {
    node_ptr = GT_LOAD_P(void, gen_ptr_0053c948);
  }
  if (node_ptr == 0)
  {
    if ((gen_data_004dbb3c & 2) == 0)
    {
      item_ptr = (LocalView_p2r9g_b11_00_002def08_ptr3 *) ((__INTPTR_TYPE__) (-1));
    }
    else
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d45c, 0x10c, gen_str_0048d4a4);
      item_ptr = (LocalView_p2r9g_b11_00_002def08_ptr3 *) ((__INTPTR_TYPE__) (-1));
    }
  }
  else
  {
    record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002def08_ptr2, node_ptr->ptr_0);
    node_ptr->s32_1c = -1;
    node_ptr->s32_20 = 0;
    GT_STORE_P(node_ptr->ptr_18 , (void *) (&node_ptr->s32_14));
    GT_STORE_P(node_ptr->ptr_14 , (void *) (&node_ptr->s32_14));
    node_ptr->s32_10 = value;
    node_ptr->s32_c = 1;
    if (((void *) record_ptr) != node_ptr)
    {
      GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002def08_ptr2, node_ptr->ptr_4));
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002def08_ptr2, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_4 , (void *) node_ptr);
      GT_STORE_P(object_ptr->ptr_0 , (void *) record_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) node_ptr);
    }
    item_ptr = GT_LOAD_P(void, gen_ptr_0053c934);
    GT_STORE_P(node_ptr->ptr_4 , (void *) gen_arru8_0053c934);
    GT_STORE_P(item_ptr->ptr_4 , (void *) node_ptr);
    GT_STORE_P(node_ptr->ptr_0 , (void *) item_ptr);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002def08_ptr3, node_ptr->ptr_8);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002def08_ptr2, node_ptr->ptr_4)->ptr_0 , (void *) node_ptr);
  }
  return item_ptr;
}
