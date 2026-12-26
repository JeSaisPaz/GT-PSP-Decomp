/* GT PSP EBOOT 0x00335148 - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_00335148(Arg0Object_30ba5b *value)
{
  Frame_00335148 frame;
  u16 word;
  s32 offset;
  LocalView_p2r9s_b12_00_00335148_ptr *object_ptr;
  u32 result;
  LocalView_p2r9s_b12_00_00335148_ptr2 *item_ptr;
  LocalView_p2r9s_b12_00_00335148_ptr3 *node_ptr;
  offset = FUN_00334938(value);
  switch (offset)
  {
    case 0x24:
      if (GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_00335148_1, value->ptr_8)->u32_0 == '\0')
    {
      object_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d53b0);
      word = 0xb;
      label_1:
      object_ptr->u16_8 = word;

      object_ptr->u32_4 = 0;
      object_ptr->u16_a = 0;
    }
    else
    {
      object_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d5388);
      object_ptr->u32_8 = 0x24;
      object_ptr->u32_4 = 0;
    }
      label_2:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00335148_ptr, value->ptr_10);

      goto label_3;

    case 0x28:
      result = 2;
      break;

    case 0x29:
      result = 3;
      break;

    case 0x2a:
      result = 6;
      break;

    case 0x2b:
      result = 7;
      break;

    case 0x2e:
      object_ptr = (void *) FUN_0035e344(0x18);
      object_ptr->u32_4 = 0;
      object_ptr->u32_c = 0;
      object_ptr->u32_10 = 0;
      object_ptr->u32_8 = 0;
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d6938);
      object_ptr->u8_14 = 0;
      frame.slot_20 = 0;
      frame.slot_1c = 0;
      node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_c);
      if (((void *) node_ptr) != GT_LOAD_P(void, object_ptr->voidptr_10))
    {
      if (node_ptr == 0)
      {
        offset = 0;
      }
      else
      {
        node_ptr->u32_4 = 0;
        node_ptr->u32_0 = 0;
        offset = object_ptr->u32_c;
      }
      object_ptr->u32_c = offset + 8;
      goto label_2;
    }
      fn_str_vector_m_insert_aux_0044b48c(&object_ptr->u16_8, node_ptr, &frame.slot_20);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00335148_ptr, value->ptr_10);
      label_3:
    if (item_ptr == 0)
    {
      GT_STORE_P(value->ptr_10 , (void *) object_ptr);
    }
    else
    {
      offset = item_ptr->s32_4;
      label_4:
      item_ptr->s32_4 = offset + (-1);

      if ((offset + (-1)) == 0)
      {
        GT_LOAD_FN(Vcall_00335148_1, GT_LOAD_P(Vtable_00335148_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
      }
      GT_STORE_P(value->ptr_10 , (void *) object_ptr);
    }

      label_5:
    result = 0;

      object_ptr->u32_4 = object_ptr->u32_4 + 1;
      break;

    case 0x3f:
      result = 8;
      break;

    case 0x5b:
      result = fn_str_empty_bracket_00334e74(value);
      break;

    case 0x5c:
      offset = FUN_00334938(value);
      if (offset == (-1))
    {
      return 0xd;
    }

    default:
      object_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d5388);
      object_ptr->u32_8 = offset;
      object_ptr->u32_4 = 0;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00335148_ptr, value->ptr_10);
      if (item_ptr == 0)
    {
      GT_STORE_P(value->ptr_10 , (void *) object_ptr);
    }
    else
    {
      offset = item_ptr->s32_4;
      item_ptr->s32_4 = offset + (-1);
      if ((offset + (-1)) == 0)
      {
        GT_LOAD_FN(Vcall_00335148_1, GT_LOAD_P(Vtable_00335148_ptr2, item_ptr->ptr_0)->ptr_4)(item_ptr);
      }
      GT_STORE_P(value->ptr_10 , (void *) object_ptr);
    }
      result = 0;
      object_ptr->u32_4 = object_ptr->u32_4 + 1;
      break;

    case 0x5e:
      if (((void *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b12_00_NestedView_00335148_1, value->ptr_8)) + (-1))) == GT_LOAD_P(void, value->voidptr_4))
    {
      object_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d53b0);
      word = 10;
      goto label_1;
    }
      object_ptr = (void *) FUN_0035e344(0xc);
      GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d5388);
      object_ptr->u32_8 = 0x5e;
      object_ptr->u32_4 = 0;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00335148_ptr, value->ptr_10);
      if (item_ptr != 0)
    {
      offset = item_ptr->s32_4;
      goto label_4;
    }
      GT_STORE_P(value->ptr_10 , (void *) object_ptr);
      goto label_5;

    case 0x7b:
      result = 4;
      break;

    case 0x7c:
      result = 1;
      break;

    case 0x7d:
      result = 5;
      break;

    case -1:
      result = 0xd;

  }

  return result;
}
/* gt-local-literal: compiler-generated switch jump table */
