/* GT PSP EBOOT 0x003f6d84 - leaf helper */
#include "gen_bulk2_3d_k.h"

u32 gen_3d_k_003f6d84(GenObj_3d_k_arg0_d4e5bd *value, u32 value2)
{
  GenFrame_003f6d84 frame;
  u32 result;
  GenObj_3d_k_003f6d84_ptr *entry;
  gen_callee_00272aa0(&frame.f_28);
  frame.f_30 = value2;
  gen_callee_00272aac(&frame.f_2c, &frame.f_30);
  if ((&frame.f_28) != (&frame.f_2c))
  {
    gen_callee_00257ad8(&frame.f_28, frame.f_2c);
  }
  gen_callee_002579ec(&frame.f_2c);
  gen_callee_00272aa0(&frame.f_24);
  entry = GT_LOAD_P(GenObj_3d_k_003f6d84_ptr, value->f_1c);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004a10bc);
  }
  GT_LOAD_FN(GenVfn_003f6d84_2, GT_LOAD_P(GenVt_003f6d84_ptr, entry->f_0)->f_cc)(entry, &frame.f_24, 1, &frame.f_28);
  if (GT_LOAD_P(GenObj_3d_k_003f6d84_obj1, frame.f_24) == 0)
  {
    gen_callee_00257b7c(gen_str_004a10bc);
  }
  result = GT_LOAD_FN(GenVfn_003f6d84_1, GT_LOAD_P(GenVt_003f6d84_obj1, GT_LOAD_P(GenObj_3d_k_003f6d84_obj1, frame.f_24)->f_0)->f_30)(GT_LOAD_P(GenObj_3d_k_003f6d84_obj1, frame.f_24));
  gen_callee_002579ec(&frame.f_24);
  gen_callee_002579ec(&frame.f_28);
  return result;
}
