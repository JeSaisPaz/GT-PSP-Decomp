/* GT PSP EBOOT 0x00081994 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_00081994(Arg0Object_d8bd08 *value, u32 value2)
{
  LocalView_p2r9s_b02_00_00081994_tmp *object_ptr;
  LocalView_p2r9s_b02_00_00081994_tmp2 *item_ptr;
  u32 result;
  LocalView_p2r9s_b02_00_00081994_ptr *node_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
  if ((item_ptr->u16_26 & 1) != 0)
  {
    object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x14)));
    if ((object_ptr != 0) && ((object_ptr->u32_18 & 1) != 0))
    {
      object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x14)));
      if ((object_ptr == 0) || ((-1) < (object_ptr->s32_18 << 0x1e)))
      {
        FUN_000818b0(value);
        FUN_00080b98(value);
        GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68)->u8_25 = '\x01' - GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68)->u8_25;
        item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68)) + ((s32) ((((u32) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68)->u8_25) * 8)))) + 0x14)));
        result = 0;
        if (item_ptr != 0)
        {
          result = item_ptr->u32_8;
        }
        FUN_000813f0(value, result);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
      }
      else
      {
        item_ptr = (LocalView_p2r9s_b02_00_00081994_tmp2 *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x10);
        node_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_8);
        item_ptr->u32_4 = 0;
        item_ptr->u32_8 = 0;
        if (node_ptr == 0)
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, node_ptr->ptr_4);
          GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00081994_1, GT_LOAD_P(Vtable_00081994_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, gt_ptr_from_u32(value2));
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, node_ptr->ptr_8);
            GT_STORE_P(node_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
            if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_00081994_1, GT_LOAD_P(Vtable_00081994_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
            }
          }
          else
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00081994_tmp2, value->ptr_68);
          }
        }
      }
      item_ptr->u32_24 = item_ptr->u32_24 & 0xfffeffff;
      FUN_00067af8(value2);
      return;
    }
  }
  return;
}
