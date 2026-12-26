/* GT PSP EBOOT 0x00216edc - leaf helper */
#include "p2r6_b08_00.h"
s32 *fn_str_joinadhoc_00216edc(s32 *object)
{
  Frame_00216edc frame;
  void *aux_ptr;
  s32 state;
  s32 status;
  s32 mode;
  s32 flag;
  s32 kind;
  s32 result;
  s32 code;
  s32 category;
  s32 condition;
  s32 signal;
  s32 phase;
  s32 level;
  s32 type_value;
  s32 status_code;
  s32 status_code_1;
  s32 status_code_2;
  s32 status_code_3;
  s32 status_code_4;
  s32 status_code_5;
  FUN_00265b3c(frame.slot_20, gen_str_004a5ec8);
  aux_ptr = FUN_00257c20(0x38, 4);
  FUN_0027a914(aux_ptr, frame.slot_20);
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_1c)[0], (void *) aux_ptr);
  thunk_FUN_b3b3_00272ab4(object, frame.slot_1c);
  FUN_00265d68(frame.slot_20);
  state = *object;
  if (state == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(state, gen_str_004a5ee0, gt_u32_from_ptr((const void *)gen_func_00226b38));
  status = *object;
  if (status == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status, gen_str_004a5ef8, gt_u32_from_ptr((const void *)gen_func_00226bf0));
  mode = *object;
  if (mode == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(mode, gen_str_004a5f14, gt_u32_from_ptr((const void *)gen_func_00226ca8));
  flag = *object;
  if (flag == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(flag, gen_str_004a5f2c, gt_u32_from_ptr((const void *)gen_func_00226d60));
  kind = *object;
  if (kind == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(kind, gen_str_004a5f48, gt_u32_from_ptr((const void *)gen_func_00226db4));
  result = *object;
  if (result == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(result, gen_str_004a5f58, gt_u32_from_ptr((const void *)gen_func_00226edc));
  code = *object;
  if (code == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(code, gen_str_004a5f64, gt_u32_from_ptr((const void *)gen_func_00227004));
  category = *object;
  if (category == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(category, gen_str_004a5f70, gt_u32_from_ptr((const void *)gen_func_002275dc));
  condition = *object;
  if (condition == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(condition, gen_str_004a5f80, gt_u32_from_ptr((const void *)gen_func_00227650));
  signal = *object;
  if (signal == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(signal, gen_str_004a5f94, gt_u32_from_ptr((const void *)gen_func_00227d58));
  phase = *object;
  if (phase == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(phase, gen_str_004a5fa0, gt_u32_from_ptr((const void *)gen_func_002276a4));
  level = *object;
  if (level == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(level, gen_str_004a5fb4, gt_u32_from_ptr((const void *)gen_func_00226ae0));
  type_value = *object;
  if (type_value == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(type_value, gen_str_004a5fc8, gt_u32_from_ptr((const void *)gen_func_002276f4));
  status_code = *object;
  if (status_code == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code, gen_str_004a5fd8, gt_u32_from_ptr((const void *)gen_func_00227890));
  status_code_1 = *object;
  if (status_code_1 == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code_1, gen_str_004a5fec, gt_u32_from_ptr((const void *)gen_func_00227d50));
  status_code_2 = *object;
  if (status_code_2 == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code_2, gen_str_004a6000, gt_u32_from_ptr((const void *)gen_func_002278d8));
  status_code_3 = *object;
  if (status_code_3 == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code_3, gen_str_004a601c, gt_u32_from_ptr((const void *)gen_func_00226a7c));
  status_code_4 = *object;
  if (status_code_4 == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code_4, gen_str_004a603c, gt_u32_from_ptr((const void *)gen_func_00227df0));
  status_code_5 = *object;
  if (status_code_5 == 0)
  {
    FUN_00257b7c(gen_str_004a5ed8);
  }
  FUN_00382fb0(status_code_5, gen_str_004a6050, gt_u32_from_ptr((const void *)gen_func_00227928));
  return object;
}
