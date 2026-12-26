/* GT PSP EBOOT 0x0021bba0 - leaf helper */
#include "gen_sg2_c5.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c5_0021bba0(u32 *object, s32 value2, GenObj_sg2_c5_arg2_440c17 *object3)
{
  GenFrame_0021bba0 frame;
  u32 result;
  void *handle;
  s64 result2;
  if (0 < value2)
  {
    handle = (void *) GT_LOAD_P(GenVt_0021bba0_object3, object3->f_0);
    if (handle == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6480);
    }
    result = gen_callee_d01c19_0027ea5c();
    handle = gen_callee_2796d8_00272f20(handle, result);
    object3 = (void *) GT_LOAD_P(void, object3->f_0_ptr1);
    if (handle == 0)
    {
      if (object3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6480);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_0021bba0_object3, object3->f_0);
      }
      handle = (void *) GT_LOAD_FN(GenVfn_0021bba0_1, GT_LOAD_P(GenVt_0021bba0_object3, object3->f_0)->f_3c)(object3);
      result2 = (s64)(__INTPTR_TYPE__) handle;
    }
    else
    {
      if (object3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a6480);
        handle = 0;
      }
      else
      {
        handle = (void *) GT_LOAD_P(GenVt_0021bba0_object3, object3->f_0);
      }
      result2 = GT_LOAD_FN(GenVfn_0021bba0_2, GT_LOAD_P(GenVt_0021bba0_object3, object3->f_0)->f_40)(object3);
    }
    gen_callee_fa0c83_002ba8b8((s32) result2, (s32) (((u64) result2) >> 0x20), frame.f_94, 0x80);
    gen_callee_fedb89_00381eb8(&frame.f_9c, frame.f_94, frame.f_9f);
    gen_callee_90caa8_002692d4(&frame.f_98, &frame.f_9c);
    if (object != (&frame.f_98))
    {
      gen_callee_a4acde_00257ad8(object, frame.f_98);
    }
    gen_callee_3403e7_002579ec(&frame.f_98);
    if (((GT_LOAD_P(u8, frame.f_9c) + (-0xc)) != gen_arru8_00570fd0) && ((handle = gen_callee_4bdea5_0035c804(GT_LOAD_P(u8, frame.f_9c) + (-4), 0xffffffff), ((u32)(__INTPTR_TYPE__) handle) < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_9c) + (-0xc), &frame.f_a0);
    }
  }
  return;
}
