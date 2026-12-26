/* GT PSP EBOOT 0x00049ea0 - leaf helper */
#include "gen_sg2_b1.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void fn_str_mcardriverparameter_00049ea0(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_43bb3a *object4)
{
  GenFrame_00049ea0 frame;
  void *handle;
  GenObj_sg2_b1_00049ea0_tmp2 *entry;
  GenObj_sg2_b1_00049ea0_ptr *entry2;
  (void) value2;
  gen_callee_233c0a_00049660(frame.f_2c, gt_ptr_from_u32(value2));
  if (frame.f_2c[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00499198);
  }
  handle = gen_callee_082a60_000493d8(frame.f_2c[0]);
  gen_callee_5725f3_002579ec(frame.f_2c);
  if (value3 < 1)
  {
    entry = gen_callee_d85d11_00092fb0(handle);
    gen_callee_be5e01_00281b1c(&frame.f_30, entry->f_88);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  else
  {
    entry = gen_callee_d85d11_00092fb0(handle);
    entry2 = GT_LOAD_P(GenObj_sg2_b1_00049ea0_ptr, object4->f_0);
    if (entry2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    handle = (void *) GT_LOAD_FN(GenVfn_00049ea0_1, GT_LOAD_P(GenVt_00049ea0_ptr, entry2->f_0)->f_3c)(entry2);
    GT_STORE_P(entry->f_88_ptr2 , (void *) handle);
  }
  return;
}
