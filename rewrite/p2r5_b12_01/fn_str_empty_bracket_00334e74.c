/* GT PSP EBOOT 0x00334e74 - leaf helper */
#include "p2r5_b12_01.h"
u32 fn_str_empty_bracket_00334e74(Arg0Object_20c907 *value)
{
  Frame_00334e74 frame;
  s32 offset;
  u32 result;
  LocalView_p2r5_b12_01_00334e74_ptr *object_ptr;
  s32 state;
  LocalView_p2r5_b12_01_00334e74_ptr2 *item_ptr;
  LocalView_p2r5_b12_01_00334e74_ptr3 *node_ptr;
  LocalView_p2r5_b12_01_00334e74_ptr4 *record_ptr;
  u8 word;
  offset = FUN_00334938(value);
  if (offset == (-1))
  {
    label_1:
    result = FUN_003348d4(gen_str_004b15b0);

  }
  else
  {
    word = 1;
    if (offset == 0x5e)
    {
      offset = FUN_00334938(value);
      word = 0;
      if (offset == (-1))
        goto label_1;
    }
    if (offset == 0x5d)
    {
      result = FUN_003348d4(gen_str_004b15cc);
    }
    else
    {
      object_ptr = FUN_0035e344(0x18);
      item_ptr = (void *) (&object_ptr->s32_8);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d53d8);
      object_ptr->s32_4 = 0;
      object_ptr->s32_8 = 0;
      object_ptr->s32_c = 0;
      object_ptr->s32_10 = 0;
      object_ptr->u8_14 = word;
      do
      {
        if ((offset == (-1)) || ((state = FUN_00334938(value), state == (-1))))
        {
          GT_LOAD_FN(Vcall_00334e74_1, GT_LOAD_P(Vtable_00334e74_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
          result = FUN_003348d4(gen_str_004b15b0);
          return result;
        }
        if (state == 0x2d)
        {
          state = FUN_00334938(value);
          if (state == (-1))
          {
            GT_LOAD_FN(Vcall_00334e74_1, GT_LOAD_P(Vtable_00334e74_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
            goto label_1;
          }
          if (state == 0x5d)
          {
            record_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
            frame.slot_28 = offset;
            frame.slot_24 = offset;
            if (((void *) record_ptr) == GT_LOAD_P(void, object_ptr->voidptr_10))
            {
              fn_str_vector_m_insert_aux_0044b48c(item_ptr, record_ptr, &frame.slot_28);
            }
            else
            {
              if (record_ptr == 0)
              {
                offset = 0;
              }
              else
              {
                record_ptr->s32_4 = offset;
                record_ptr->s32_0 = offset;
                offset = object_ptr->s32_c;
              }
              object_ptr->s32_c = offset + 8;
            }
            frame.slot_30 = 0x2d;
            frame.slot_2c = 0x2d;
            node_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
            if (((void *) node_ptr) == GT_LOAD_P(void, object_ptr->voidptr_10))
            {
              fn_str_vector_m_insert_aux_3a7d_0044b48c(item_ptr, node_ptr, &frame.slot_30);
            }
            else
            {
              if (node_ptr == 0)
              {
                offset = 0;
              }
              else
              {
                node_ptr->u32_4 = 0x2d;
                node_ptr->u32_0 = 0x2d;
                offset = object_ptr->s32_c;
              }
              object_ptr->s32_c = offset + 8;
            }
            break;
          }
          record_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
          frame.slot_38 = offset;
          frame.slot_34 = state;
          if (((void *) record_ptr) == GT_LOAD_P(void, object_ptr->voidptr_10))
          {
            fn_str_vector_m_insert_aux_0044b48c(item_ptr, record_ptr, &frame.slot_38);
          }
          else
          {
            if (record_ptr == 0)
            {
              offset = 0;
            }
            else
            {
              record_ptr->s32_4 = state;
              record_ptr->s32_0 = offset;
              offset = object_ptr->s32_c;
            }
            object_ptr->s32_c = offset + 8;
          }
          state = FUN_00334938(value);
        }
        else
        {
          record_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
          frame.slot_40 = offset;
          frame.slot_3c = offset;
          if (((void *) record_ptr) == GT_LOAD_P(void, object_ptr->voidptr_10))
          {
            fn_str_vector_m_insert_aux_0044b48c(item_ptr, record_ptr, &frame.slot_40);
          }
          else
          {
            if (record_ptr == 0)
            {
              offset = 0;
            }
            else
            {
              record_ptr->s32_4 = offset;
              record_ptr->s32_0 = offset;
              offset = object_ptr->s32_c;
            }
            object_ptr->s32_c = offset + 8;
          }
        }
        offset = state;
      }
      while (state != 0x5d);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r5_b12_01_00334e74_ptr, value->ptr_10);
      if (item_ptr == 0)
      {
        GT_STORE_P(value->ptr_10 , object_ptr);
      }
      else
      {
        offset = item_ptr->s32_4;
        item_ptr->s32_4 = offset + (-1);
        if ((offset + (-1)) == 0)
        {
          GT_LOAD_FN(Vcall_00334e74_2, GT_LOAD_P(Vtable_00334e74_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
        }
        GT_STORE_P(value->ptr_10 , object_ptr);
      }
      result = 0;
      object_ptr->s32_4 = object_ptr->s32_4 + 1;
    }
  }
  return result;
}
