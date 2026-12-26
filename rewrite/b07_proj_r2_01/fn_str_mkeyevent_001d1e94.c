/* GT PSP EBOOT 0x001d1e94 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mkeyevent_001d1e94(u32 value, u32 value2, s32 value3, Arg3Object_55b7f4 *value4)
{
  Frame_001d1e94 frame;
  u32 result;
  LocalView_b07_proj_r2_01_001d1e94_tmp2 *object_ptr;
  LocalView_b07_proj_r2_01_001d1e94_tmp3 *item_ptr;
  LocalView_b07_proj_r2_01_001d1e94_ptr *node_ptr;
  (void) value;
  (void) value2;
  if (value3 == 6)
  {
    FUN_001d1df4(&frame.slot_30, gt_ptr_from_u32(value2));
    FUN_6c6e_001a7370(&frame.slot_2c, value4);
    FUN_0019f54c(frame.slot_28, ((void *) value4) + 4);
    item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30);
    item_ptr->u32_1c = frame.slot_2c;
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a2e2c, frame.slot_28[0]);
    }
    FUN_001d1b7c(object_ptr, frame.slot_28[0]);
    item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_8);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_8);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2de0);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    result = GT_LOAD_FN(Vcall_001d1e94_1, GT_LOAD_P(Vtable_001d1e94_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    object_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30);
    item_ptr->u32_28 = result;
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_c);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_c);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2de0);
      item_ptr = 0;
    }
    else
    {
      (void) item_ptr;
    }
    result = GT_LOAD_FN(Vcall_001d1e94_1, GT_LOAD_P(Vtable_001d1e94_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr);
    item_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30);
    object_ptr->u32_2c = result;
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_10);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_10);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2de0);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001d1e94_1_f, GT_LOAD_P(Vtable_001d1e94_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    item_ptr->u32_34 = result;
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_14);
    }
    else
    {
      node_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_ptr, value4->ptr_14);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2de0);
      item_ptr = 0;
    }
    else
    {
      (void) item_ptr;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001d1e94_1_f, GT_LOAD_P(Vtable_001d1e94_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
    GT_LOAD_P(LocalView_b07_proj_r2_01_001d1e94_tmp3, frame.slot_30)->u32_38 = result;
    FUN_002579ec(frame.slot_28);
    FUN_002579ec(&frame.slot_2c);
    FUN_002579ec(&frame.slot_30);
  }
  return;
}
