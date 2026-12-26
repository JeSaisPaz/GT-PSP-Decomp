/* GT PSP EBOOT 0x002e30c0 - leaf helper */
#include "p2r9g_b11_00.h"
LocalView_p2r9g_b11_00_002e30c0_ptr3 *fn_sgxport_002e30c0(Arg0Object_539fc6 *value, s32 value2, u32 value3, void *value4, void *value5)
{
  s16 state;
  LocalView_p2r9g_b11_00_002e30c0_ptr *object_ptr;
  LocalView_p2r9g_b11_00_002e30c0_ptr2 *item_ptr;
  u32 word;
  LocalView_p2r9g_b11_00_002e30c0_ptr3 *node_ptr;
  s16 *aux_ptr;
  LocalView_p2r9g_b11_00_002e30c0_tmp2 *record_ptr;
  s32 count;
  s32 index;
  node_ptr = 0;
  if ((-1) < ((s32 *) GT_LOAD_P(void, gen_ptr_0053c9a8))[2])
  {
    node_ptr = GT_LOAD_P(void, gen_ptr_0053c9a8);
  }
  if (node_ptr == 0)
  {
    if ((gen_data_004dbb3c & 2) == 0)
    {
      node_ptr = 0;
    }
    else
    {
      fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d908, 0x37e, gen_str_0048d9f0);
      node_ptr = 0;
    }
  }
  else
  {
    aux_ptr = ((void *) node_ptr) + 0x38;
    count = 1;
    object_ptr = (void *) aux_ptr;
    do
    {
      count = count - 1;
      object_ptr->s16_0 = -1;
      object_ptr = (LocalView_p2r9g_b11_00_002e30c0_ptr *) (((u8 *) object_ptr) + 2);
    }
    while ((-1) < count);
    record_ptr = 0;
    if (((s32) ((__INTPTR_TYPE__) value4)) < 1)
    {
      label_1:
      GT_STORE_P(node_ptr->ptr_10 , (void *) value);

      node_ptr->s32_8 = value2;
      node_ptr->s32_20 = 0;
      GT_STORE_P(node_ptr->ptr_18 , (void *) (&node_ptr->s32_14));
      node_ptr->s32_1c = -1;
      GT_STORE_P(node_ptr->ptr_14 , (void *) (&node_ptr->s32_14));
      node_ptr->u8_53 = 0xc;
      node_ptr->u16_4c = 0x1000;
      node_ptr->s8_36 = (s8) ((__INTPTR_TYPE__) value4);
      node_ptr->s32_24 = 0;
      node_ptr->s32_28 = 0;
      node_ptr->s32_2c = 0;
      node_ptr->s32_30 = 0;
      node_ptr->u8_52 = 0xc;
      node_ptr->s16_34 = (s16) value3;
      node_ptr->u16_40 = 0x1000;
      node_ptr->u16_48 = 0x1000;
      node_ptr->u16_4a = 0x1000;
      node_ptr->u16_44 = 0x1000;
      node_ptr->u16_46 = 0x1000;
      node_ptr->s32_3c = 0;
      node_ptr->u16_42 = 0;
      node_ptr->u8_50 = 0;
      node_ptr->u8_51 = 0;
      FUN_002e28d8(&node_ptr->u16_5c);
      node_ptr->u16_5c = 0xffff;
      node_ptr->s32_a8 = 0;
      node_ptr->s32_ac = 0;
      node_ptr->s32_b0 = 0;
      node_ptr->s32_b4 = 0;
      FUN_e041_002d81cc(value3);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_0);
      if (((void *) object_ptr) != node_ptr)
      {
        GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4));
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) node_ptr);
        GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
        GT_STORE_P(node_ptr->ptr_0 , (void *) node_ptr);
      }
      record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_tmp2, value->ptr_18);
      GT_STORE_P(node_ptr->ptr_4 , (void *) (&value->ptr_18));
      GT_STORE_P(record_ptr->ptr_4 , (void *) node_ptr);
      word = value->u32_c;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
      value->u32_c = word | 2;
      GT_STORE_P(item_ptr->ptr_0 , (void *) node_ptr);
    }
    else
    {
      /* value4 voices: allocate each slot (stop at the first failure), check them, then bind them */
      count = (s32) ((__INTPTR_TYPE__) value4);
      for (index = 0; index < count; index++)
      {
        state = (s16) FUN_002eb0fc(value5, index);
        aux_ptr[index] = state;
        if (state < 0)
          goto label_2;
        FUN_002e5e94(state, gen_code_002e2ef4, aux_ptr);
      }
      for (index = 0; index < count; index++)
      {
        if (aux_ptr[index] < 0)
        {
          if ((gen_data_004dbb3c & 2) != 0)
          {
            fn_str_s_s_d_s_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb44), gen_str_0048d908, 0x39e, gen_str_0048d9dc);
          }
          goto label_2;
        }
      }
      for (index = 0; index < count; index++)
      {
        FUN_002e5e94(aux_ptr[index], gen_code_002e2f58, node_ptr);
      }
      goto label_1;
      label_2:
      for (index = 0; index < count; index++)
      {
        if ((-1) < aux_ptr[index])
        {
          FUN_002eb874(aux_ptr[index], 3, 0, 0);
          FUN_002eb1a8(aux_ptr[index]);
        }
      }
      if (node_ptr != 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_0);
        if (((void *) object_ptr) != node_ptr)
        {
          GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) node_ptr);
          GT_STORE_P(item_ptr->ptr_0 , (void *) object_ptr);
          GT_STORE_P(node_ptr->ptr_0 , (void *) node_ptr);
        }
        record_ptr = GT_LOAD_P(void, gen_ptr_0053c9a4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) gen_arru8_0053c9a4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) node_ptr);
        GT_STORE_P(node_ptr->ptr_0 , (void *) record_ptr);
        GT_STORE_P(GT_LOAD_P(LocalView_p2r9g_b11_00_002e30c0_ptr3, node_ptr->ptr_4)->ptr_0 , (void *) node_ptr);
      }
      node_ptr = 0;
    }
  }
  return node_ptr;
}
