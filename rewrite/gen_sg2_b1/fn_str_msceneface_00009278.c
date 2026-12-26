/* GT PSP EBOOT 0x00009278 - leaf helper */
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

u32 fn_str_msceneface_00009278(u32 *object, u32 value2, s32 value3, GenObj_sg2_b1_arg3_ef0541 *object4)
{
  GenFrame_00009278 frame;
  u32 result;
  s32 state;
  GenObj_sg2_b1_00009278_ptr *entry;
  u32 offset;
  (void) value2;
  result = 0;
  if (0 < value3)
  {
    gen_callee_0903e4_000078f8(&frame.f_30, value2);
    entry = GT_LOAD_P(GenObj_sg2_b1_00009278_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00494418);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(GenVt_00009278_ptr, entry->f_0);
    }
    GT_LOAD_FN(GenVfn_00009278_1, GT_LOAD_P(GenVt_00009278_ptr, entry->f_0)->f_c)(frame.f_2c, entry);
    offset = (*((u32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)))) - 1;
    if ((*((u32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)))) <= offset)
    {
      gen_callee_61df07_00356edc(gen_str_004945b8);
    }
    if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (-4)))))
    {
      gen_callee_960a21_00384ff8(frame.f_2c);
    }
    if ((*((s8 *) (GT_LOAD_P(u8, frame.f_2c[0]) + (s32) offset))) != '/')
    {
      gen_callee_fedb89_00381eb8(&frame.f_38, gen_arru8_004945cc, &frame.f_3d);
      gen_callee_ed6479_00385124(&frame.f_34, frame.f_2c, &frame.f_38);
      gen_callee_4782e4_003815e0(frame.f_2c, &frame.f_34);
      if (((GT_LOAD_P(u8, frame.f_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_34) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_34) + (-0xc), &frame.f_3e);
      }
      if (((GT_LOAD_P(u8, frame.f_38) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_38) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_38) + (-0xc), &frame.f_3f);
      }
    }
    if (GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00009278_1, frame.f_30) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_0049448c);
      result = 0x24590000;
    }
    else
    {
      result = GT_LOAD_P(GenObj_sg2_b1_GenObjNest_00009278_1, frame.f_30)->f_e8;
    }
    gen_callee_c7158a_00007774(result, frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c[0]) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c[0]) + (-0xc), &frame.f_40);
    }
    gen_callee_3403e7_002579ec(&frame.f_30);
    result = 1;
  }
  gen_callee_be5e01_00281b1c(&frame.f_3c, result);
  if (object != (&frame.f_3c))
  {
    gen_callee_a4acde_00257ad8(object, frame.f_3c);
  }
  return gen_callee_3403e7_002579ec(&frame.f_3c);
}
