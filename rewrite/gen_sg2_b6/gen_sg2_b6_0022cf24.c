/* GT PSP EBOOT 0x0022cf24 - leaf helper */
#include "gen_sg2_b6.h"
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

u32 gen_sg2_b6_0022cf24(s32 *object)
{
  GenFrame_0022cf24 frame;
  s32 state;
  u8 *handle;
  u32 result;
  u32 *handle2;
  u32 *handle3;
  handle = frame.f_40;
  frame.f_6c[0] = '\0';
  frame.f_48 = 0;
  state = gen_callee_16a0e8_0032dd40(gen_arrs32_00565170, frame.f_6c, handle, 0x20, &frame.f_48);
  gen_callee_0f94bd_00294c1c(&frame.f_44, 3);
  if (state == 0)
  {
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14);
    gen_callee_7fbf53_00293a6c(&frame.f_5c, 0);
    if (handle2 != (&frame.f_5c))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_5c);
    }
    gen_callee_3403e7_002579ec(&frame.f_5c);
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14)) + 4);
    gen_callee_fedb89_00381eb8(&frame.f_64, gen_arru8_0048a67c, &frame.f_6e);
    gen_callee_90caa8_002692d4(&frame.f_60, &frame.f_64);
    if (handle2 != (&frame.f_60))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_60);
    }
    gen_callee_3403e7_002579ec(&frame.f_60);
    if ((GT_LOAD_P(u8, frame.f_64) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_64) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_64) + (-0xc), &frame.f_70);
      }
    }
    handle3 = &frame.f_68;
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14)) + 8);
    gen_callee_be5e01_00281b1c(handle3, 0);
    if (handle2 != handle3)
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_68);
    }
  }
  else
  {
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14);
    gen_callee_7fbf53_00293a6c(&frame.f_4c, frame.f_6c[0]);
    if (handle2 != (&frame.f_4c))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_4c);
    }
    gen_callee_3403e7_002579ec(&frame.f_4c);
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14)) + 4);
    if (frame.f_6c[0] == '\0')
    {
      handle = gen_arru8_0048a67c;
    }
    gen_callee_fedb89_00381eb8(&frame.f_54, handle, &frame.f_6d);
    gen_callee_90caa8_002692d4(&frame.f_50, &frame.f_54);
    if (handle2 != (&frame.f_50))
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_50);
    }
    gen_callee_3403e7_002579ec(&frame.f_50);
    if ((GT_LOAD_P(u8, frame.f_54) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_54) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_54) + (-0xc), &frame.f_6f);
      }
    }
    handle3 = &frame.f_58;
    result = frame.f_48;
    if (frame.f_6c[0] == '\0')
    {
      result = 0;
    }
    handle2 = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44)->f_14)) + 8);
    gen_callee_be5e01_00281b1c(handle3, result);
    if (handle2 != handle3)
    {
      gen_callee_a4acde_00257ad8(handle2, frame.f_58);
    }
  }
  gen_callee_3403e7_002579ec(handle3);
  if (((void *) object) != (&frame.f_44))
  {
    gen_callee_05ffee_00257ad8(object, GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0022cf24_1, frame.f_44));
  }
  return gen_callee_3403e7_002579ec(&frame.f_44);
}
