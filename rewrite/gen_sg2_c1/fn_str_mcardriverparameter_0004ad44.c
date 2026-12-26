/* GT PSP EBOOT 0x0004ad44 - leaf helper */
#include "gen_sg2_c1.h"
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

void fn_str_mcardriverparameter_0004ad44(u32 value, u32 value2, s32 value3, GenObj_sg2_c1_arg3_629c55 *object4)
{
  GenFrame_0004ad44 frame;
  void *handle;
  u32 result;
  void *handle2;
  s32 *handle3;
  s64 state;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_8fc638_00049660(gt_u32_from_ptr(&frame.f_2c), value2);
    if (frame.f_2c == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499198);
    }
    handle = gen_callee_6b0eb2_000493d8(frame.f_2c);
    gen_callee_5725f3_002579ec(&frame.f_2c);
    gen_callee_c2dca7_00093574(handle, 1);
    handle2 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
    if (handle2 == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00499158);
    }
    result = gen_callee_91e219_00267f34();
    handle2 = gen_callee_2796d8_00272f20(handle2, result);
    handle3 = (void *) GT_LOAD_P(void, object4->f_0_ptr1);
    if (handle2 == 0)
    {
      if (handle3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00499158);
        handle2 = 0;
      }
      else
      {
        (void) handle2;
      }
      state = GT_LOAD_FN(GenVfn_0004ad44_2, GT_LOAD_P(GenVt_0004ad44_object4, *(GT_PTR32(GenVt_0004ad44_object4) *) handle3)->f_50)(handle3);
    }
    else
    {
      if (handle3 == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_00499158);
        handle2 = 0;
      }
      else
      {
        (void) handle2;
      }
      GT_LOAD_FN(GenVfn_0004ad44_3, GT_LOAD_P(GenVt_0004ad44_object4, *(GT_PTR32(GenVt_0004ad44_object4) *) handle3)->f_c)(frame.f_28, handle3);
      state = gen_callee_b78d5f_0012c308(GT_LOAD_P(u8, frame.f_28[0]));
      if (state == (-1))
      {
        if ((value3 != 1) && (((void *) GT_LOAD_P(void, object4->f_4)) != 0))
        {
          result = GT_LOAD_FN(GenVfn_0004ad44_1, GT_LOAD_P(GenVt_0004ad44_obj1, ((GenObj_sg2_c1_0004ad44_obj1 *) GT_LOAD_P(void, object4->f_4))->f_0)->f_3c)(((GenObj_sg2_c1_0004ad44_obj1 *) GT_LOAD_P(void, object4->f_4)));
          gen_callee_b140dd_00093290(handle, result);
        }
        if ((2 < value3) && (((void *) GT_LOAD_P(void, object4->f_8)) != 0))
        {
          result = GT_LOAD_FN(GenVfn_0004ad44_1, GT_LOAD_P(GenVt_0004ad44_obj2, ((GenObj_sg2_c1_0004ad44_obj2 *) GT_LOAD_P(void, object4->f_8))->f_0)->f_3c)(((GenObj_sg2_c1_0004ad44_obj2 *) GT_LOAD_P(void, object4->f_8)));
          gen_callee_d2b451_000930ec(handle, result);
        }
        if ((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) == gen_arru8_00570fd0)
        {
          return;
        }
        if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff) < 1)
        {
          gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
          return;
        }
        return;
      }
      if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((gt_xadd3_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff, (s32) state) < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
      }
    }
    gen_callee_88ed5c_00093190(handle, 0, (u32) state, (u32) (((u64) state) >> 32));
    if ((value3 != 1) && (((void *) GT_LOAD_P(void, object4->f_4)) != 0))
    {
      result = GT_LOAD_FN(GenVfn_0004ad44_1, GT_LOAD_P(GenVt_0004ad44_obj1, ((GenObj_sg2_c1_0004ad44_obj1 *) GT_LOAD_P(void, object4->f_4))->f_0)->f_3c)(((GenObj_sg2_c1_0004ad44_obj1 *) GT_LOAD_P(void, object4->f_4)));
      gen_callee_b140dd_00093290(handle, result);
    }
  }
  return;
}
