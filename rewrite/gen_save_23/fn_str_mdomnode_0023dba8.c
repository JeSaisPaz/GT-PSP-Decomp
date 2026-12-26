/* GT PSP EBOOT 0x0023dba8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mdomnode_0023dba8(u32 *object, u32 value2, s32 value3, GenObj_save_23_arg3_3c023c *object4)
{
  GenFrame_0023dba8 frame;
  u32 result;
  s32 state;
  GenObj_save_23_0023dba8_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_2e6928_0023ce90(&frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
      entry = GT_LOAD_P(GenObj_save_23_0023dba8_ptr, object4->f_0);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_save_23_0023dba8_ptr, object4->f_0);
    }
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9b98);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0023dba8_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_0023dba8_1, GT_LOAD_P(GenVt_0023dba8_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    result = gen_callee_f3c838_0023cf7c(frame.f_28, &frame.f_2c);
    gen_callee_be5e01_00281b1c(&frame.f_24, result);
    if (object != (&frame.f_24))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_24);
    }
    gen_callee_3403e7_002579ec(&frame.f_24);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    gen_callee_5725f3_002579ec(&frame.f_28);
  }
  return;
}
