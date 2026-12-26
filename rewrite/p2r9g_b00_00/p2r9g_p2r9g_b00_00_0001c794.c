/* GT PSP EBOOT 0x0001c794 - leaf helper */
#include "p2r9g_b00_00.h"
void p2r9g_p2r9g_b00_00_0001c794(s32 *object, s32 value2, Arg2Object_cccdcf *object3)
{
  Frame_0001c794 frame;
  LocalView_p2r9g_b00_00_0001c794_tmp *object_ptr;
  LocalView_p2r9g_b00_00_0001c794_tmp2 *item_ptr;
  s32 state;
  float value_f;
  s32 offset;
  LocalView_p2r9g_b00_00_0001c794_ptr *node_ptr;
  LocalView_p2r9g_b00_00_0001c794_ptr2 *record_ptr;
  u8 *aux_ptr;
  s32 delta;
  u32 result;
  u32 call_result;
  float scale_f;
  if (2 < value2)
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c794_ptr, object3->ptr_0);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00495294);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_0001c794_1, GT_LOAD_P(Vtable_0001c794_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c794_ptr, object3->ptr_4);
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_00495294);
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_0001c794_1, GT_LOAD_P(Vtable_0001c794_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    object_ptr = (void *) FUN_0001bc44(gt_fpu_from_bits(result));
    if (((s32) (object_ptr->s32_c + 1)) < ((s32) gen_data_004dead0))
    {
      object_ptr = ((void *) object_ptr) + 0x10;
    }
    item_ptr = (void *) FUN_0001bc44(gt_fpu_from_bits(call_result));
    if ((object_ptr != 0) && (item_ptr != 0))
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c794_ptr, object3->ptr_8);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_00495294);
        state = 0;
      }
      else
      {
        (void) state;
      }
      state = GT_LOAD_FN(Vcall_0001c794_2, GT_LOAD_P(Vtable_0001c794_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr);
      FUN_70d5_00294c1c(frame.slot_4c, state);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b00_00_0001c794_tmp2, item_ptr->ptr_c);
      offset = object_ptr->s32_c;
      if (0 < state)
      {
        delta = 0;
        do
        {
          scale_f = (float) FUN_0031acfc((float) ((__INTPTR_TYPE__) ((u8 *) ((__INTPTR_TYPE__) (((u32) (((s32) ((__INTPTR_TYPE__) ((void *) item_ptr))) - offset)) + 1)))));
          record_ptr = (void *) (((u8 *) GT_LOAD_P(void, gen_ptr_004deacc)) + ((gt_fpu_trunc_w(scale_f) + object_ptr->s32_c) * 0x10));
          value_f = gt_fpu_cvt_s_w((s32) FUN_2dd3_0012c290(record_ptr->u32_0, record_ptr->u32_4));
          value_f = (float) FUN_0031acfc((float) value_f);
          aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0001c794_1, frame.slot_4c[0])->voidptr_14) + (delta * 4);
          FUN_00048c18(&frame.slot_50, 0, record_ptr->u32_0, record_ptr->u32_4, (u32) gt_fpu_trunc_w(value_f));
          delta = delta + 1;
          if (((void *) aux_ptr) != (&frame.slot_50))
          {
            FUN_00257ad8(aux_ptr, frame.slot_50);
          }
          FUN_002579ec(&frame.slot_50);
        }
        while (state != delta);
      }
      if (((void *) object) != frame.slot_4c)
      {
        FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_p2r9g_b00_00_NestedView_0001c794_1, frame.slot_4c[0]));
      }
      FUN_002579ec(frame.slot_4c);
    }
  }
  return;
}
