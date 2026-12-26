/* GT PSP EBOOT 0x0001c5bc - leaf helper */
#include "p2r9g_b00_00.h"
void p2r9g_p2r9g_b00_00_0001c5bc(s32 *object, s32 value2, Arg2Object_d3a3ac *object3)
{
  Frame_0001c5bc frame;
  float value_f;
  LocalView_p2r9g_b00_00_0001c5bc_tmp *object_ptr;
  void *cursor;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b00_00_0001c5bc_ptr *item_ptr;
  LocalView_p2r9g_b00_00_0001c5bc_ptr2 *node_ptr;
  u8 *call_ptr;
  u32 result;
  u8 *data_ptr;
  if (2 < value2)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c5bc_ptr, object3->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00495294);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_0001c5bc_1_f, GT_LOAD_P(Vtable_0001c5bc_ptr, item_ptr->ptr_0)->ptr_54)(item_ptr));
    object_ptr = (void *) FUN_0001bc44(gt_fpu_from_bits(result));
    if (object_ptr != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c5bc_ptr, object3->ptr_4);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_00495294);
        cursor = 0;
      }
      else
      {
        (void) cursor;
      }
      cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0001c5bc_1, GT_LOAD_P(Vtable_0001c5bc_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr));
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c5bc_ptr, object3->ptr_8);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_00495294);
      }
      aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0001c5bc_1, GT_LOAD_P(Vtable_0001c5bc_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr));
      FUN_00294c1c(frame.slot_3c, aux_ptr);
      cursor = cursor + object_ptr->s32_c;
      if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
      {
        cursor = 0;
      }
      if (((s32) (__INTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_004dead0))) <= ((s32) (__INTPTR_TYPE__) (cursor)))
      {
        cursor = GT_LOAD_P(void, gen_ptr_004dead0) + (-1);
      }
      if (aux_ptr != 0)
      {
        object_ptr = 0;
        do
        {
          data_ptr = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) object_ptr) + (u32) (__UINTPTR_TYPE__) cursor));
          temp_ptr = data_ptr;
          if (((s32) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_004dead0))))) <= ((s32) ((((u32) ((__UINTPTR_TYPE__) ((void *) object_ptr))) + ((u32) ((__UINTPTR_TYPE__) cursor))))))
          {
            temp_ptr = GT_LOAD_P(void, gen_ptr_004dead0) + (-1);
          }
          node_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_004deacc)) + (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x10));
          temp_ptr = (void *) FUN_0012c290(node_ptr->u32_0, node_ptr->u32_4);
          value_f = (float) FUN_0031acfc(gt_fpu_cvt_s_w((s32) (__INTPTR_TYPE__) temp_ptr));
          call_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0001c5bc_1, frame.slot_3c[0])->voidptr_14) + (((s32) ((__INTPTR_TYPE__) object_ptr)) * 4);
          FUN_00048c18(&frame.slot_40, 0, node_ptr->u32_0, node_ptr->u32_4, (u32) gt_fpu_trunc_w(value_f));
          object_ptr = ((void *) object_ptr) + 1;
          if (((void *) call_ptr) != (&frame.slot_40))
          {
            FUN_00257ad8(call_ptr, frame.slot_40);
          }
          FUN_002579ec(&frame.slot_40);
        }
        while (aux_ptr != object_ptr);
      }
      if (((void *) object) != frame.slot_3c)
      {
        FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0001c5bc_1, frame.slot_3c[0]));
      }
      FUN_002579ec(frame.slot_3c);
    }
  }
  return;
}
