/* GT PSP EBOOT 0x00014c38 - leaf helper */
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

u32 gen_sg2_b1_00014c38(GT_PTR32(s32) *object, s32 value2, GenObj_sg2_b1_arg2_06509b *object3)
{
  GenFrame_00014c38 frame;
  u32 result;
  s32 state;
  GenObj_sg2_b1_00014c38_ptr *entry;
  GenFp_00014c38_ptr2 word;
  if (value2 < 1)
  {
    gen_callee_eedbb6_00272aac(&frame.f_68, gen_arrs32_004f2ed8);
    if (object != (&frame.f_68))
    {
      gen_callee_1a9d02_00257ad8(object, GT_LOAD_P(s32, frame.f_68));
    }
    return gen_callee_3403e7_002579ec(&frame.f_68);
  }
  else
  {
    entry = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, object3->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_00494d34);
      state = 0;
    }
    else
    {
      (void) state;
    }
    result = GT_LOAD_FN(GenVfn_00014c38_1, GT_LOAD_P(GenVt_00014c38_ptr, entry->f_0)->f_3c)(entry);
    frame.f_40 = gen_callee_fb0444_00317420(result);
    frame.f_30 = frame.f_40;
    gen_callee_7bbc93_0027d3f4(frame.f_3c);
    entry = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]);
    if (GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00494e8c);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0])->f_0_u32;
    }
    word = GT_LOAD_FN(GenFp_00014c38_ptr2, GT_LOAD_P(GenVt_00014c38_ptr, entry->f_0)->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_48, gen_arru8_00494e94, frame.f_6b);
    gen_callee_90caa8_002692d4(frame.f_44, &frame.f_48);
    gen_callee_be5e01_00281b1c(frame.f_4c, (s32) ((s16) frame.f_40));
    (*word)(entry, frame.f_44, frame.f_4c);
    gen_callee_3403e7_002579ec(frame.f_4c);
    gen_callee_3403e7_002579ec(frame.f_44);
    if ((GT_LOAD_P(u8, frame.f_48) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_48) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_48) + (-0xc), &frame.f_6e);
      }
    }
    entry = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]);
    if (GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00494e8c);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0])->f_0_u32;
    }
    word = GT_LOAD_FN(GenFp_00014c38_ptr2, GT_LOAD_P(GenVt_00014c38_ptr, entry->f_0)->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_54, gen_str_00494e9c, &frame.f_6c);
    gen_callee_90caa8_002692d4(frame.f_50, &frame.f_54);
    gen_callee_be5e01_00281b1c(frame.f_58, (((u32) frame.f_40) >> 16) & 255);
    (*word)(entry, frame.f_50, frame.f_58);
    gen_callee_3403e7_002579ec(frame.f_58);
    gen_callee_3403e7_002579ec(frame.f_50);
    if ((GT_LOAD_P(u8, frame.f_54) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_54) + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_54) + (-0xc), &frame.f_6f);
      }
    }
    entry = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]);
    if (GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00494e8c);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0])->f_0_u32;
    }
    word = GT_LOAD_FN(GenFp_00014c38_ptr2, GT_LOAD_P(GenVt_00014c38_ptr, entry->f_0)->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_60, gen_arru8_00494ea4, &frame.f_6d);
    gen_callee_90caa8_002692d4(frame.f_5c, &frame.f_60);
    gen_callee_be5e01_00281b1c(frame.f_64, (((u32) frame.f_40) >> 24) & 255);
    (*word)(entry, frame.f_5c, frame.f_64);
    gen_callee_3403e7_002579ec(frame.f_64);
    gen_callee_3403e7_002579ec(frame.f_5c);
    if (((GT_LOAD_P(u8, frame.f_60) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_60) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_60) + (-0xc), &frame.f_70);
    }
    if (((void *) object) != frame.f_3c)
    {
      gen_callee_1a9d02_00257ad8(object, GT_LOAD_P(GenObj_sg2_b1_00014c38_ptr, frame.f_3c[0]));
    }
    return gen_callee_3403e7_002579ec(frame.f_3c);
  }
}
