/* GT PSP EBOOT 0x00416988 - leaf helper */
#include "g2m_b16.h"
void *gen_g2m_b16_00416988(s8 value)
{
  Frame_00416988 frame;
  void *aux_ptr;
  if (value == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_00573154) != 0)
    {
      return GT_LOAD_P(void, gen_ptr_00573154);
    }
    aux_ptr = (void *) FUN_00257c20(0x14, 4);
    FUN_00229ed0(aux_ptr);
    GT_STORE_P(gen_ptr_00573154 , aux_ptr);
    FUN_00257a28(aux_ptr);
    FUN_00299d14(frame.slot_20);
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a8388);
    }
    FUN_00297acc(frame.slot_20[0], gt_u32_from_ptr((const void *) gen_func_00416988));
    FUN_4202_002579ec(frame.slot_20);
  }
  else
  {
    if (GT_LOAD_P(void, gen_ptr_00573154) != 0)
    {
      FUN_00257970(GT_LOAD_P(void, gen_ptr_00573154));
    }
    GT_STORE_P(gen_ptr_00573154 , 0);
  }
  return GT_LOAD_P(void, gen_ptr_00573154);
}
