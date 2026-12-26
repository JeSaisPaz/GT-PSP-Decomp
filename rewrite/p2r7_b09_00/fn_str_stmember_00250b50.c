/* GT PSP EBOOT 0x00250b50 - leaf helper */
#include "p2r7_b09_00.h"
void *fn_str_stmember_00250b50(void *value, Arg1Object_66e487 *value2, Arg2Object_082040 *value3)
{
  Frame_00250b50 frame;
  u32 result;
  u32 call_result;
  void *aux_ptr;
  LocalView_p2r7_b09_00_00250b50_ptr *object_ptr;
  LocalView_p2r7_b09_00_00250b50_obj2 *temp_ptr;
  LocalView_p2r7_b09_00_00250b50_tmp4 *item_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r7_b09_00_00250b50_tmp7 *node_ptr;
  Vtable_00250b50_ptr2 *record_ptr;
  if (value2->u8_58 == '\0')
  {
    FUN_0027d3f4(&frame.slot_58);
    node_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, value2->ptr_44);
    GT_STORE_P(frame.slot_40 , ((void *) value2) + 0x3c);
    if (GT_LOAD_P(void, frame.slot_40) != node_ptr)
    {
      GT_STORE_P(frame.slot_3c , (void *) (&value3->ptr_18));
      do
      {
        object_ptr = FUN_00257c20(0x18, 4);
        FUN_00272acc(object_ptr);
        GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004b2b88);
        FUN_6c6e_0026572c(((void *) object_ptr) + 0x14, ((void *) node_ptr) + 0x40);
        GT_STORE_P(frame.slot_70 , object_ptr);
        thunk_FUN_00257ab8(frame.slot_64, &frame.slot_70);
        thunk_FUN_6c6e_00272abc(frame.slot_54, frame.slot_64);
        FUN_002579ec(frame.slot_64);
        item_ptr = GT_LOAD_P(void, node_ptr->voidptr_14);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ab594);
        }
        offset = item_ptr->s32_10;
        item_ptr = GT_LOAD_P(void, value3->voidptr_1c);
        if (value3->s32_1c == 0)
        {
          if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, value3->ptr_18) == 0)
          {
            FUN_00257b7c(gen_str_004ab540);
            item_ptr = 0;
          }
          else
          {
            item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, value3->ptr_18)->voidptr_c);
          }
        }
        delta = node_ptr->s32_14;
        if (delta == 0)
        {
          FUN_00257b7c(gen_str_004ab594);
        }
        FUN_00253b54(&frame.slot_68, delta + 0xc, GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_3c), ((void *) item_ptr) + offset);
        temp_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_68);
        if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_68) == 0)
        {
          FUN_00257b7c(gen_str_004ab5e0);
          item_ptr = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_68))[0]);
        GT_LOAD_FN(Vcall_00250b50_2, record_ptr->ptr_f0)(frame.slot_50, temp_ptr);
        FUN_002579ec(&frame.slot_68);
        temp_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_58);
        if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_58) == 0)
        {
          FUN_00257b7c(gen_arru8_004ab604);
          item_ptr = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, frame.slot_58))[0]);
        GT_LOAD_FN(Vcall_00250b50_3, record_ptr->ptr_a0)(temp_ptr, frame.slot_54, frame.slot_50);
        node_ptr = thunk_FUN_0035b100(node_ptr);
        FUN_002579ec(frame.slot_50);
        FUN_002579ec(frame.slot_54);
      }
      while (GT_LOAD_P(void, frame.slot_40) != node_ptr);
    }
    thunk_FUN_00257a78(value, &frame.slot_58);
    FUN_002579ec(&frame.slot_58);
  }
  else
  {
    node_ptr = GT_LOAD_P(void, value3->voidptr_1c);
    if (value3->s32_1c == 0)
    {
      if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, value3->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_004ab540);
        node_ptr = 0;
      }
      else
      {
        node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, value3->ptr_18)->voidptr_c);
      }
    }
    temp_ptr = GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_obj2, value3->ptr_14);
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab548);
      item_ptr = 0;
    }
    record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) temp_ptr)[0]);
    result = GT_LOAD_FN(Vcall_00250b50_1, record_ptr->ptr_120)(temp_ptr);
    FUN_002910d0(frame.slot_50, node_ptr, result, 0x10);
    temp_ptr = (void *) GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0]);
    if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ab5f8);
      node_ptr = 0;
    }
    else
    {
      node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0])->voidptr_0);
    }
    result = GT_LOAD_FN(Vcall_00250b50_4, node_ptr->ptr_dc)(temp_ptr, 0);
    if (GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ab5f8);
    }
    call_result = GT_LOAD_FN(Vcall_00250b50_1, GT_LOAD_P(Vtable_00250b50_obj1, ((LocalView_p2r7_b09_00_00250b50_obj1 *) GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0]))->ptr_0)->ptr_d8)(GT_LOAD_P(LocalView_p2r7_b09_00_00250b50_tmp7, frame.slot_50[0]));
    aux_ptr = FUN_00257c20(0x18, 4);
    FUN_00252018(aux_ptr, result, call_result, 0, 0);
    GT_STORE_P(frame.slot_6c , aux_ptr);
    FUN_00257ab8(frame.slot_54, &frame.slot_6c);
    GT_STORE_P(frame.slot_5c , value2);
    thunk_FUN_00257ab8(&frame.slot_58, &frame.slot_5c);
    FUN_7a4f_00253b54(&frame.slot_60, &frame.slot_58, frame.slot_54, result);
    if (frame.slot_60 == 0)
    {
      FUN_00257b7c(gen_str_004ab5e0);
    }
    FUN_5ca4_00252974(frame.slot_60);
    FUN_4202_002579ec(&frame.slot_60);
    thunk_FUN_00257a78(value, frame.slot_50);
    FUN_002579ec(&frame.slot_58);
    FUN_002579ec(frame.slot_54);
    FUN_002579ec(frame.slot_50);
  }
  return value;
}
