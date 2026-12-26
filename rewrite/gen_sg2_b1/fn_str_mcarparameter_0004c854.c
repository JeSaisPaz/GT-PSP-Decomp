/* GT PSP EBOOT 0x0004c854 - leaf helper */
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

void fn_str_mcarparameter_0004c854(u8 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_9dc3b2 *object4)
{
  GenFrame_0004c854 frame;
  void *handle;
  void *handle2;
  u32 result;
  s32 word;
  GenObj_sg2_b1_0004c854_ptr *entry;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_9be2f7_000507c4(frame.f_2c, value2);
    if (frame.f_2c[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004993bc);
    }
    handle = gen_callee_18f7a7_00050678(frame.f_2c[0]);
    gen_callee_5725f3_002579ec(frame.f_2c);
    entry = GT_LOAD_P(GenObj_sg2_b1_0004c854_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499394);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_0004c854_ptr, entry->f_0);
    }
    handle2 = (void *) GT_LOAD_FN(GenVfn_0004c854_1, GT_LOAD_P(GenVt_0004c854_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_sg2_b1_0004c854_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499394);
    }
    result = GT_LOAD_FN(GenVfn_0004c854_2, GT_LOAD_P(GenVt_0004c854_ptr, entry->f_0)->f_d8)(entry);
    handle = gen_callee_d5833a_000a2abc(handle, handle2, result);
    gen_callee_6e05c0_00281b1c(&frame.f_30, handle);
    if (((void *) object) != (&frame.f_30))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_30);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
