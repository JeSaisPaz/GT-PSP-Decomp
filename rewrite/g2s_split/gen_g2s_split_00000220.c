/* GT PSP EBOOT 0x00000220 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_00000220(s32 value, void *value2)
{
  Frame_00000220 frame;
  s32 offset;
  u32 result;
  void *aux_ptr;
  LocalView_g2s_split_00000220_ptr *object_ptr;
  s32 delta;
  s32 state;
  object_ptr = (void *) frame.slot_3f0;
  fn_str_usersbrk_0037371c(0);
  delta = 0;
  if (0 < value)
  {
    aux_ptr = value2;
    GT_STORE_P(frame.slot_3f0[0] , (void *) value2);
    while (1)
    {
      delta = delta + 1;
      offset = FUN_00331f60(aux_ptr);
      aux_ptr = (((u8 *) aux_ptr) + offset) + 1;
      object_ptr = ((void *) object_ptr) + 4;
      if ((0x13 < delta) || (value <= (((u8 *) aux_ptr) - ((u8 *) value2))))
        break;
      GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
    }

  }
  GT_STORE_P(frame.slot_3f0[delta] , 0);
  FUN_0037613c(frame.slot_3a0);
  result = sceKernelGetModuleIdByAddress_004768d8(gt_u32_from_ptr((const void *) gen_func_0000010c));
  state = FUN_00375f58(result, frame.slot_3a0);
  if (state < 0)
  {
    sceKernelExitThread_00476aa8(1);
    return 1;
  }
  gt_k0()[1] = gt_u32_from_ptr(frame.slot_3a0);
  FUN_00373b1c(gen_code_004767dc);
  FUN_00000000();
  do
  {
    result = fn_str_scripts_gt5m_application_00000628(delta, frame.slot_3f0);
    FUN_00373d5c(result);
    FUN_f5f9_00373b1c();
    FUN_00000000();
  }
  while (1);
}
