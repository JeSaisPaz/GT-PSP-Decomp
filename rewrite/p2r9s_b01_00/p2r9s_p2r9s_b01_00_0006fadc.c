/* GT PSP EBOOT 0x0006fadc - leaf helper */
#include "p2r9s_b01_00.h"
void p2r9s_p2r9s_b01_00_0006fadc(Arg0Object_2a09a7 *value, u32 value2)
{
  u8 word;
  LocalView_p2r9s_b01_00_0006fadc_tmp *object_ptr;
  LocalView_p2r9s_b01_00_0006fadc_tmp2 *item_ptr;
  LocalView_p2r9s_b01_00_0006fadc_ptr *node_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
  if ((item_ptr->u16_26 & 1) == 0)
  {
    label_1:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);

  }
  else
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x14)));
    if (object_ptr == 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
    }
    else
    {
      if ((object_ptr->u32_18 & 1) != 0)
      {
        object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x14)));
        if (object_ptr == 0)
        {
          word = item_ptr->u8_25;
          label_2:
          item_ptr = (LocalView_p2r9s_b01_00_0006fadc_tmp2 *) (((u8 *) (((void *) item_ptr) + (((u32) word) * 8))) + 0x10);

          node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
          item_ptr->u32_4 = 0;
          item_ptr->u32_8 = 0;
          if (node_ptr == 0)
          {
            label_3:
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);

          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_4);
            GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, gt_ptr_from_u32(value2));
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_8);
              GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
              if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
                goto label_3;
              }
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
            }
          }
          item_ptr->s8_25 = '\x01' - item_ptr->s8_25;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
        }
        else
        {
          if ((-1) < (object_ptr->s32_18 << 0x1e))
          {
            word = item_ptr->u8_25;
            goto label_2;
          }
          item_ptr = (LocalView_p2r9s_b01_00_0006fadc_tmp2 *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x10);
          node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
          item_ptr->u32_4 = 0;
          item_ptr->u32_8 = 0;
          if (node_ptr == 0)
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_4);
            GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9s_b01_00_0006fadc_tmp2 *) (((u8 *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, gt_ptr_from_u32(value2));
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_8);
              GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9s_b01_00_0006fadc_tmp2 *) (((u8 *) item_ptr) + (-1)));
              if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
                item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
              }
              else
              {
                item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
              }
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_c);
            }
          }
        }
        item_ptr->u32_24 = item_ptr->u32_24 & 0xfffeffff;
        FUN_00067af8(value2);
        goto label_1;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
    }
  }
  if ((item_ptr->u16_26 & 1) == 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) ((((u8 *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8))) + 0x14)));
  if (object_ptr == 0)
  {
    return;
  }
  if ((object_ptr->u32_18 & 1) == 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) ((((u8 *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8))) + 0x14)));
  if (object_ptr == 0)
  {
    word = item_ptr->u8_25;
  }
  else
  {
    if ((object_ptr->s32_18 << 0x1e) < 0)
    {
      item_ptr = (LocalView_p2r9s_b01_00_0006fadc_tmp2 *) ((((u8 *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8))) + 0x10);
      node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
      item_ptr->u32_4 = 0;
      item_ptr->u32_8 = 0;
      if (node_ptr == 0)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_4);
        GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_8);
          GT_STORE_P(node_ptr->ptr_8 , (void *) (((u8 *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
          }
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
        }
      }
      goto label_4;
    }
    word = item_ptr->u8_25;
  }
  item_ptr = (void *) ((((u8 *) item_ptr) + (((u32) word) * 8)) + 0x10);
  node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
  item_ptr->u32_4 = 0;
  item_ptr->u32_8 = 0;
  if (node_ptr == 0)
  {
    label_5:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);

  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (void *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_0006fadc_1, GT_LOAD_P(Vtable_0006fadc_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
        goto label_5;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
    }
  }
  item_ptr->s8_25 = '\x01' - item_ptr->s8_25;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_0006fadc_tmp2, value->ptr_14);
  label_4:
  item_ptr->u32_24 = item_ptr->u32_24 & 0xfffeffff;

  FUN_00067af8(value2);
  return;
}
