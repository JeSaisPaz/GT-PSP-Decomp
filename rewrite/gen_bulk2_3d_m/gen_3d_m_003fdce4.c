/* GT PSP EBOOT 0x003fdce4 - leaf helper */
#include "gen_bulk2_3d_m.h"

void *gen_3d_m_003fdce4(s8 value)
{
  GenFrame_003fdce4 frame;
  void *handle;
  if (value == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_00572da4) != 0)
    {
      return GT_LOAD_P(void, gen_ptr_00572da4);
    }
    handle = gen_callee_00257c20(0x80, 4);
    gen_callee_001c59dc(handle);
    GT_STORE_P(gen_ptr_00572da4 , handle);
    gen_callee_00257a28(handle);
    gen_callee_00299d14(frame.f_20);
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004a2398);
    }
    gen_callee_00297acc(frame.f_20[0], gt_u32_from_ptr((const void *)gen_func_003fdce4));
    gen_callee2_002579ec(frame.f_20);
  }
  else
  {
    if (GT_LOAD_P(void, gen_ptr_00572da4) != 0)
    {
      gen_callee_00257970(GT_LOAD_P(void, gen_ptr_00572da4));
    }
    GT_STORE_P(gen_ptr_00572da4 , 0);
  }
  return GT_LOAD_P(void, gen_ptr_00572da4);
}
