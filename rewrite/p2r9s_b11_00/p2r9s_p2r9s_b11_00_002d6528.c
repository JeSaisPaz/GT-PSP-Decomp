/* GT PSP EBOOT 0x002d6528 - leaf helper */
#include "p2r9s_b11_00.h"
void p2r9s_p2r9s_b11_00_002d6528(s32 value)
{
  LocalView_p2r9s_b11_00_002d6528_ptr3 *object_ptr;
  s16 state;
  LocalView_p2r9s_b11_00_002d6528_ptr *item_ptr;
  LocalView_p2r9s_b11_00_002d6528_ptr2 *node_ptr;
  LocalView_p2r9s_b11_00_002d6528_ptr3 *record_ptr;
  s32 status;
  s32 result;
  void *aux_ptr;
  s32 call_result;
  do
  {
    item_ptr = (void *) fn_sgxbmg_002d5e74(value, gen_arru8_0048cc44);
    if (item_ptr == 0)
    {
      return;
    }
    status = 0;
    FUN_002e7808();
    state = ((s16) item_ptr->s32_10) + (-1);
    aux_ptr = 0;
    result = 0;
    value = -1;
    item_ptr->s16_10 = state;
    call_result = 0;
    if (state < 1)
    {
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d6528_ptr, item_ptr->ptr_0);
      item_ptr->s32_c = 0;
      status = item_ptr->s32_18;
      aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_44);
      result = item_ptr->s32_1c;
      value = (s32) item_ptr->s16_12;
      call_result = item_ptr->s32_24;
      if (((void *) record_ptr) != item_ptr)
      {
        GT_STORE_P(record_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d6528_ptr, item_ptr->ptr_4));
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b11_00_002d6528_ptr, item_ptr->ptr_4);
        GT_STORE_P(item_ptr->ptr_4 , (void *) item_ptr);
        GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) item_ptr);
      }
      object_ptr = GT_LOAD_P(void, gen_ptr_0053c610);
      GT_STORE_P(item_ptr->ptr_4 , (void *) gen_arru8_0053c610);
      GT_STORE_P(object_ptr->ptr_4 , (void *) item_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
      GT_STORE_P(GT_LOAD_P(LocalView_p2r9s_b11_00_002d6528_ptr, item_ptr->ptr_4)->ptr_0 , (void *) item_ptr);
    }
    FUN_002e782c();
    if (status != 0)
    {
      result = 0;
      FUN_a7cb_002d45c8(status);
    }
    if (aux_ptr != 0)
    {
      ((FnPtr_002d6528_ptr4_0) aux_ptr)(result, call_result);
    }
  }
  while ((-1) < value);
  return;
}
