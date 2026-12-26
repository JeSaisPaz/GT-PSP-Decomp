/* GT PSP EBOOT 0x00079990 - leaf helper */
#include "p2r9s_b01_00.h"
void p2r9s_p2r9s_b01_00_00079990(float fvalue, Arg1Object_08d91d *value2)
{
  Frame_00079990 frame;
  LocalView_p2r9s_b01_00_00079990_tmp *object_ptr;
  LocalView_p2r9s_b01_00_00079990_tmp2 *item_ptr;
  u32 result;
  LocalView_p2r9s_b01_00_00079990_ptr *node_ptr;
  LocalView_p2r9s_b01_00_00079990_ptr2 *record_ptr;
  LocalView_p2r9s_b01_00_00079990_ptr3 *owner_ptr;
  s32 state;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58);
  if ((((item_ptr->u16_26 & 1) == 0) || ((object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) item_ptr) + ((s32) ((1 - ((u32) item_ptr->u8_25)) * 8)))) + 0x14))), object_ptr == 0))) || ((object_ptr->u32_18 & 1) == 0))
    goto label_1;
  item_ptr->u32_24 = item_ptr->u32_24 & 0xfffeffff;
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58);
  item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) object_ptr) + ((s32) ((1 - ((u32) object_ptr->u8_25)) * 8)))) + 0x14)));
  if ((item_ptr == 0) || ((-1) < (item_ptr->s32_18 << 0x1e)))
  {
    FUN_000793bc(value2);
    GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58)->u8_25 = '\x01' - GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58)->u8_25;
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) ((((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58)) + ((s32) ((((u32) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, value2->ptr_58)->u8_25) * 8)))) + 0x14)));
    result = 0;
    if (item_ptr != 0)
    {
      result = item_ptr->u32_8;
    }
    FUN_002bdf40(&frame.slot_40, result, value2, 0x50);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c);
    owner_ptr = (void *) (&value2->ptr_54);
    value2->u32_50 = frame.slot_40;
    if (((void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c)) != GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr3, value2->ptr_54))
    {
      if (GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c) == 0)
      {
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, owner_ptr->ptr_0);
      }
      else
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c))[1] + 1;
        record_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, owner_ptr->ptr_0);
      }
      if (record_ptr == 0)
      {
        label_2:
        GT_STORE_P(owner_ptr->ptr_0 , (void *) node_ptr);

      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, record_ptr->ptr_4);
        GT_STORE_P(record_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00079990_4, GT_LOAD_P(Vtable_00079990_ptr2, record_ptr->ptr_0)->ptr_8)(record_ptr, fvalue);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, record_ptr->ptr_8);
          GT_STORE_P(record_ptr->ptr_8 , (void *) (((void *) item_ptr) + (-1)));
          if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00079990_4, GT_LOAD_P(Vtable_00079990_ptr2, record_ptr->ptr_0)->ptr_c)(record_ptr, 0.0f);
            goto label_2;
          }
          GT_STORE_P(owner_ptr->ptr_0 , (void *) node_ptr);
        }
        else
        {
          GT_STORE_P(owner_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c));
        }
      }
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_ptr, frame.slot_3c);
    }
    if (node_ptr == 0)
    {
      label_3:
      node_ptr = (void *) GT_LOAD_P(void, value2->voidptr_50);

    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, node_ptr->ptr_4);
      GT_STORE_P(node_ptr->ptr_4 , (void *) (((void *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00079990_5, GT_LOAD_P(Vtable_00079990_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, node_ptr->ptr_8);
        GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9s_b01_00_00079990_tmp2 *) (((u8 *) item_ptr) + (-1)));
        if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00079990_4, GT_LOAD_P(Vtable_00079990_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0.0f);
          goto label_3;
        }
        node_ptr = (void *) GT_LOAD_P(void, value2->voidptr_50);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(void, value2->voidptr_50);
      }
    }
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_00079990_5, GT_LOAD_P(Vtable_00079990_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
    }
    FUN_000796fc(value2);
  }
  else
  {
    object_ptr = (LocalView_p2r9s_b01_00_00079990_tmp *) ((((u8 *) object_ptr) + ((s32) ((1 - ((u32) object_ptr->u8_25)) * 8))) + 0x10);
    node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    if ((node_ptr != 0) && ((item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (LocalView_p2r9s_b01_00_00079990_tmp2 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
    {
      GT_LOAD_FN(Vcall_00079990_5, GT_LOAD_P(Vtable_00079990_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, 0);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_00079990_tmp2, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , (LocalView_p2r9s_b01_00_00079990_tmp2 *) (((u8 *) item_ptr) + (-1)));
      if (item_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
      {
        GT_LOAD_FN(Vcall_00079990_4, GT_LOAD_P(Vtable_00079990_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr, 0.0f);
      }
    }
  }
  FUN_5ca4_00067af8(value2->u32_60);
  label_1:
  state = FUN_00067aec(value2->u32_60);

  if ((((state == 0) && ((state = FUN_00067120(value2->u32_60), state == 0))) && ((state = FUN_0007938c(value2), state != 0))) && (0.0f < fvalue))
  {
    state = GT_LOAD_FN(Vcall_00079990_1, GT_LOAD_P(Vtable_00079990_obj1, ((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50))->ptr_0)->ptr_1c)(((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50)));
    if (state == 0)
    {
      GT_LOAD_FN(Vcall_00079990_2, GT_LOAD_P(Vtable_00079990_obj1, ((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50))->ptr_0)->ptr_38)(GenMulF(fvalue, 60.0f), gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x50))));
    }
    else
    {
      GT_LOAD_FN(Vcall_00079990_3, GT_LOAD_P(Vtable_00079990_obj1, ((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50))->ptr_0)->ptr_34)(((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50)));
      GT_LOAD_FN(Vcall_00079990_2, GT_LOAD_P(Vtable_00079990_obj1, ((LocalView_p2r9s_b01_00_00079990_obj1 *) GT_LOAD_P(void, value2->voidptr_50))->ptr_0)->ptr_38)(0, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x50))));
    }
  }
  return;
}
