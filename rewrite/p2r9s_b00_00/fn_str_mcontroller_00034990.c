/* GT PSP EBOOT 0x00034990 - leaf helper */
#include "p2r9s_b00_00.h"
void fn_str_mcontroller_00034990(u32 *object, u32 value2, s32 value3, Arg3Object_cda467 *object4)
{
  Frame_00034990 frame;
  u8 *aux_ptr;
  u32 state;
  u32 result;
  s32 status;
  u32 mode;
  LocalView_p2r9s_b00_00_00034990_tmp5 *object_ptr;
  void *temp_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr2 *item_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr3 *node_ptr;
  u16 *call_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr5 *record_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr6 *owner_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr7 *target_ptr;
  LocalView_p2r9s_b00_00_00034990_ptr8 *slot_ptr;
  s32 flag;
  if (4 < value3)
  {
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr6, object4->ptr_0);
    if (owner_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497a2c);
      status = 0;
    }
    else
    {
      (void) status;
    }
    state = GT_LOAD_FN(Vcall_00034990_1, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_3c)(owner_ptr);
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr6, object4->ptr_4);
    if (owner_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497a2c);
    }
    GT_LOAD_FN(Vcall_00034990_2, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_c)(&frame.slot_44, owner_ptr);
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr6, object4->ptr_8);
    if (owner_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497a2c);
      status = 0;
    }
    else
    {
      (void) status;
    }
    result = GT_LOAD_FN(Vcall_00034990_1, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_3c)(owner_ptr);
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr6, object4->ptr_c);
    if (owner_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497a2c);
    }
    GT_LOAD_FN(Vcall_00034990_2, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_c)(frame.slot_40, owner_ptr);
    status = FUN_00331fd8(GT_LOAD_P(u8, frame.slot_40[0]), gen_str_00497b38);
    owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr6, object4->ptr_10);
    if (owner_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497a2c);
    }
    mode = GT_LOAD_FN(Vcall_00034990_1, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_3c)(owner_ptr);
    FUN_000338f0(&frame.slot_48, value2);
    if (frame.slot_48 == 0)
    {
      FUN_00257b7c(gen_str_00497ab4);
    }
    owner_ptr = (void *) FUN_00033498(frame.slot_48, 0);
    FUN_4202_002579ec(&frame.slot_48);
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00034990_3, GT_LOAD_P(Vtable_00034990_ptr6, owner_ptr->ptr_0)->ptr_10)(owner_ptr, result));
    slot_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr8, object_ptr->ptr_4);
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr3, slot_ptr->ptr_0);
    call_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_4);
    result = 0;
    if (((void *) call_ptr) != node_ptr)
    {
      result = 0;
      do
      {
        if ((state == node_ptr->u16_0) && ((target_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr7, node_ptr->ptr_4), ((void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8)) != target_ptr)))
        {
          do
          {
            temp_ptr = (void *) FUN_000334a8(target_ptr->u32_0);
            flag = FUN_00331fd8(temp_ptr, GT_LOAD_P(u8, frame.slot_44));
            if (flag == 0)
            {
              if (status == 0)
              {
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, target_ptr->ptr_4);
                item_ptr = (void *) (&target_ptr->ptr_4);
                if (GT_LOAD_P(void, target_ptr->voidptr_8) == object_ptr)
                {
                  label_1:
                  frame.slot_4e = (u8) gen_u8_004d8614;

                  frame.slot_4d = (u8) mode;
                  record_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_8);
                  if (record_ptr != GT_LOAD_P(void, target_ptr->voidptr_c))
                    goto label_2;
                  fn_str_vector_m_insert_aux_003891c8(item_ptr, record_ptr, &frame.slot_4e);
                  goto label_3;
                }
                if (object_ptr->u8_1 == mode)
                {
                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
                }
                else
                {
                  do
                  {
                    if (GT_LOAD_P(void, target_ptr->voidptr_8) == (((void *) object_ptr) + 2))
                      goto label_1;
                    aux_ptr = ((void *) object_ptr) + 3;
                    object_ptr = ((void *) object_ptr) + 2;
                  }
                  while ((*aux_ptr) != mode);
                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
                }
              }
              else
              {
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, target_ptr->ptr_10);
                item_ptr = (void *) (&target_ptr->ptr_10);
                if (((void *) object_ptr) == GT_LOAD_P(void, target_ptr->voidptr_14))
                {
                  label_4:
                  frame.slot_4e = (u8) gen_u8_004d8610;

                  frame.slot_4d = (u8) mode;
                  record_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_14);
                  if (record_ptr == GT_LOAD_P(void, target_ptr->voidptr_18))
                  {
                    fn_str_vector_m_insert_aux_00389028(item_ptr, record_ptr, &frame.slot_4e);
                  }
                  else
                  {
                    label_2:
                    object_ptr = 0;

                    if (record_ptr != 0)
                    {
                      record_ptr->u8_0 = frame.slot_4e;
                      record_ptr->u8_1 = frame.slot_4d;
                      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_tmp5, item_ptr->ptr_4);
                    }
                    GT_STORE_P(item_ptr->ptr_4 , (void *) (((void *) object_ptr) + 2));
                  }
                  label_3:
                  result = 1;

                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
                }
                else
                  if (mode == object_ptr->u8_1)
                {
                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
                }
                else
                {
                  do
                  {
                    if (GT_LOAD_P(void, target_ptr->voidptr_14) == ((LocalView_p2r9s_b00_00_00034990_tmp5 *) (((u8 *) object_ptr) + 2)))
                      goto label_4;
                    aux_ptr = ((u8 *) object_ptr) + 3;
                    object_ptr = (LocalView_p2r9s_b00_00_00034990_tmp5 *) (((u8 *) object_ptr) + 2);
                  }
                  while (mode != (*aux_ptr));
                  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
                }
              }
            }
            else
            {
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b00_00_00034990_ptr2, node_ptr->ptr_8);
            }
            target_ptr = (LocalView_p2r9s_b00_00_00034990_ptr7 *) (((u8 *) target_ptr) + 28);
          }
          while (((void *) item_ptr) != target_ptr);
          call_ptr = (void *) GT_LOAD_P(void, slot_ptr->voidptr_4);
        }
        node_ptr = (LocalView_p2r9s_b00_00_00034990_ptr3 *) (((u8 *) node_ptr) + 16);
      }
      while (((void *) node_ptr) != call_ptr);
    }
    FUN_00281b1c(&frame.slot_4c, result);
    if (object != (&frame.slot_4c))
    {
      FUN_00257ad8(object, frame.slot_4c);
    }
    FUN_002579ec(&frame.slot_4c);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_40[0]), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_40[0]) + (-0xc), &frame.slot_4f);
    }
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_44), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_44) + (-0xc), &frame.slot_50);
    }
  }
  return;
}
