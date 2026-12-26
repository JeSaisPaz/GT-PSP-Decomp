/* GT PSP EBOOT 0x001c5c34 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001c5c34(void *value)
{
  Frame_001c5c34 frame;
  void *aux_ptr;
  if (GT_LOAD_P(void, gen_ptr_00572da4) == 0)
  {
    aux_ptr = (void *) FUN_00257c20(0x80, 4);
    fn_str_projects_8de5_001c59dc(aux_ptr);
    GT_STORE_P(gen_ptr_00572da4 , aux_ptr);
    FUN_00257a28(aux_ptr);
    FUN_00299d14(&frame.slot_20);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a2398);
    }
    FUN_00297acc(frame.slot_20, gt_u32_from_ptr((const void *)gen_func_003fdce4));
    FUN_4202_002579ec(&frame.slot_20);
  }
  frame.slot_1c[0] = (s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, gen_ptr_00572da4));
  thunk_FUN_e187_00272ab4(value, frame.slot_1c);
  return;
}
