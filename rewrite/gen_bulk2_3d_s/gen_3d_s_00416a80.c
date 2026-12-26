/* GT PSP EBOOT 0x00416a80 - leaf helper */
#include "gen_bulk2_3d_s.h"

void *gen_3d_s_00416a80(s8 value)
{
  GenFrame_00416a80 frame;
  void *handle;
  if (value == '\0')
  {
    if (GT_LOAD_P(void, gen_ptr_00573158) != 0)
    {
      return GT_LOAD_P(void, gen_ptr_00573158);
    }
    handle = gen_callee_00257c20(0x14, 4);
    gen_callee_0022dd30(handle);
    GT_STORE_P(gen_ptr_00573158 , handle);
    gen_callee_00257a28(handle);
    gen_callee_00299d14(frame.f_20);
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004a8b38);
    }
    gen_callee_00297acc(frame.f_20[0], gt_u32_from_ptr((const void *)gen_func_00416a80));
    gen_callee_002579ec(frame.f_20);
  }
  else
  {
    if (GT_LOAD_P(void, gen_ptr_00573158) != 0)
    {
      gen_callee_00257970(GT_LOAD_P(void, gen_ptr_00573158));
    }
    GT_STORE_P(gen_ptr_00573158 , 0);
  }
  return GT_LOAD_P(void, gen_ptr_00573158);
}
