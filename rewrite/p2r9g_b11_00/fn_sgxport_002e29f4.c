/* GT PSP EBOOT 0x002e29f4 - leaf helper */
#include "p2r9g_b11_00.h"
LocalView_p2r9g_b11_00_002e29f4_tmp *fn_sgxport_002e29f4(s32 value, s32 value2)
{
  LocalView_p2r9g_b11_00_002e29f4_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002e29f4_ptr *item_ptr;
  LocalView_p2r9g_b11_00_002e29f4_ptr2 *node_ptr;
  s32 word;
  s32 data_word;
  LocalView_p2r9g_b11_00_002e29f4_ptr3 *record_ptr;
  LocalView_p2r9g_b11_00_002e29f4_ptr4 *owner_ptr;
  owner_ptr = 0;
  if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c990))[2])
  {
    owner_ptr = GT_LOAD_P(void, gen_ptr_0053c990);
  }
  if (owner_ptr == 0)
  {
    if ((gen_data_004dbb3c & 2) == 0)
    {
      object_ptr = (LocalView_p2r9g_b11_00_002e29f4_tmp *) ((__INTPTR_TYPE__) (-1));
    }
    else
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d908, 0x260, gen_str_0048d980);
      object_ptr = (LocalView_p2r9g_b11_00_002e29f4_tmp *) ((__INTPTR_TYPE__) (-1));
    }
  }
  else
  {
    owner_ptr->s32_24 = 0;
    GT_STORE_P(owner_ptr->ptr_1c , (void *) (&owner_ptr->s32_18));
    owner_ptr->s32_34 = 0;
    owner_ptr->s32_20 = -1;
    GT_STORE_P(owner_ptr->ptr_2c , (void *) (&owner_ptr->s32_28));
    owner_ptr->s32_30 = -1;
    GT_STORE_P(owner_ptr->ptr_18 , (void *) (&owner_ptr->s32_18));
    owner_ptr->s32_10 = value2;
    GT_STORE_P(owner_ptr->ptr_28 , (void *) (&owner_ptr->s32_28));
    owner_ptr->s32_c = 1;
    owner_ptr->s32_14 = value;
    if (value == 1)
    {
      record_ptr = (void *) gen_arrs32_0053c9d4;
      node_ptr = ((void *) owner_ptr) + 0x38;
      do
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_tmp, record_ptr->ptr_4);
        word = record_ptr->s32_8;
        data_word = record_ptr->s32_c;
        node_ptr->s32_0 = record_ptr->s32_0;
        record_ptr = ((void *) record_ptr) + 0x10;
        GT_STORE_P(node_ptr->ptr_4 , (void *) object_ptr);
        node_ptr->s32_8 = word;
        node_ptr->s32_c = data_word;
        node_ptr = (LocalView_p2r9g_b11_00_002e29f4_ptr2 *) (((u8 *) node_ptr) + 16);
      }
      while (((void *) record_ptr) != gen_arrs32_0053ca34);
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_ptr4, owner_ptr->ptr_0);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_ptr4, owner_ptr->ptr_0);
    }
    if (((void *) node_ptr) != owner_ptr)
    {
      GT_STORE_P(node_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_ptr4, owner_ptr->ptr_4));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_ptr4, owner_ptr->ptr_4);
      GT_STORE_P(owner_ptr->ptr_4 , (void *) owner_ptr);
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
      GT_STORE_P(owner_ptr->ptr_0 , (void *) owner_ptr);
    }
    object_ptr = GT_LOAD_P(void, gen_ptr_0053c97c);
    GT_STORE_P(owner_ptr->ptr_4 , (void *) gen_arru8_0053c97c);
    GT_STORE_P(object_ptr->ptr_4 , (void *) owner_ptr);
    GT_STORE_P(owner_ptr->ptr_0 , (void *) object_ptr);
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_ptr4, owner_ptr->ptr_4)->ptr_0 , (void *) owner_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e29f4_tmp, owner_ptr->ptr_8);
  }
  return object_ptr;
}
