/* GT PSP EBOOT 0x0003ecb8 - leaf helper */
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

u32 fn_str_frame_num_0003ecb8(s32 *object, void *object2)
{
  GenFrame_0003ecb8 frame;
  s32 *handle;
  GenObj_sg2_c1_0003ecb8_ptr2 *entry;
  GenVt_0003ecb8_tmp *entry2;
  GT_PTR32(s32) *handle2;
  u32 word;
  GenFp_0003ecb8_ptr4 word2;
  u32 *handle3;
  s32 offset;
  GT_STORE_P(frame.f_38 , object);
  gen_callee_4009c1_0003d8b4(&frame.f_58, object2);
  if (frame.f_58 == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_00498584);
  }
  frame.f_3c = gen_callee_2aa47b_0003d77c(frame.f_58);
  gen_callee_5725f3_002579ec(&frame.f_58);
  offset = 0;
  GT_STORE_P(frame.f_40 , (GenObj_sg2_c1_GenObjNest_0003ecb8_1 *) gen_callee_4dbf22_fix8f3214_0008ab9c(frame.f_3c));
  word = GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_1, frame.f_40)->f_e8;
  gen_callee_0f94bd_00294c1c(&frame.f_54, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  while (1)
  {
    word = GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_1, frame.f_40)->f_e8;
    if (((s32) ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18))) <= offset)
      break;
    entry = gen_callee_7b4019_fix6ebfb0_0008aba8(frame.f_3c, offset);
    gen_callee_7bbc93_0027d3f4(frame.f_50);
    handle = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]);
    if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00498708);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0])->f_0_ptr);
    }
    word2 = GT_LOAD_FN(GenFp_0003ecb8_ptr4, entry2->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_60, gen_arru8_00498710, &frame.f_89);
    gen_callee_90caa8_002692d4(frame.f_5c, &frame.f_60);
    word = entry->f_0;
    gen_callee_da1299_0025ba8c(frame.f_64, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    (*word2)(handle, frame.f_5c, frame.f_64);
    gen_callee_3403e7_002579ec(frame.f_64);
    gen_callee_3403e7_002579ec(frame.f_5c);
    handle3 = (void *) (GT_LOAD_P(u8, frame.f_60) + (-0xc));
    if (handle3 != gen_arru32_00570fd0)
    {
      if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_60) + (-4), 0xffffffff) < 1)
      {
        gen_callee_dfb6e0_0038142c(handle3, &frame.f_8d);
      }
    }
    handle = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]);
    if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00498708);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0])->f_0_ptr);
    }
    word2 = GT_LOAD_FN(GenFp_0003ecb8_ptr4, entry2->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_6c, gen_str_00498718, &frame.f_8a);
    gen_callee_90caa8_002692d4(frame.f_68, &frame.f_6c);
    word = entry->f_4;
    gen_callee_da1299_0025ba8c(frame.f_70, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    (*word2)(handle, frame.f_68, frame.f_70);
    gen_callee_3403e7_002579ec(frame.f_70);
    gen_callee_3403e7_002579ec(frame.f_68);
    handle3 = (void *) (GT_LOAD_P(u8, frame.f_6c) + (-0xc));
    if (handle3 != gen_arru32_00570fd0)
    {
      if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_6c) + (-4), 0xffffffff) < 1)
      {
        gen_callee_dfb6e0_0038142c(handle3, &frame.f_8e);
      }
    }
    handle = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]);
    if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00498708);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0])->f_0_ptr);
    }
    word2 = GT_LOAD_FN(GenFp_0003ecb8_ptr4, entry2->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_78, gen_str_00498724, &frame.f_8b);
    gen_callee_90caa8_002692d4(frame.f_74, &frame.f_78);
    word = entry->f_c;
    gen_callee_da1299_0025ba8c(frame.f_7c, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    (*word2)(handle, frame.f_74, frame.f_7c);
    gen_callee_3403e7_002579ec(frame.f_7c);
    gen_callee_3403e7_002579ec(frame.f_74);
    handle3 = (void *) (GT_LOAD_P(u8, frame.f_78) + (-0xc));
    if (handle3 != gen_arru32_00570fd0)
    {
      if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_78) + (-4), 0xffffffff) < 1)
      {
        gen_callee_dfb6e0_0038142c(handle3, &frame.f_8f);
      }
    }
    handle = (void *) GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]);
    if (GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_00498708);
      entry2 = 0;
    }
    else
    {
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0])->f_0_ptr);
    }
    word2 = GT_LOAD_FN(GenFp_0003ecb8_ptr4, entry2->f_a0);
    gen_callee_fedb89_00381eb8(&frame.f_84, gen_str_00498734, &frame.f_8c);
    gen_callee_90caa8_002692d4(frame.f_80, &frame.f_84);
    word = entry->f_10;
    gen_callee_da1299_0025ba8c(frame.f_88, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
    (*word2)(handle, frame.f_80, frame.f_88);
    gen_callee_3403e7_002579ec(frame.f_88);
    gen_callee_3403e7_002579ec(frame.f_80);
    handle3 = (void *) (GT_LOAD_P(u8, frame.f_84) + (-0xc));
    if (handle3 != gen_arru32_00570fd0)
    {
      if (gt_xadd_0035c804(GT_LOAD_P(u8, frame.f_84) + (-4), 0xffffffff) < 1)
      {
        gen_callee_dfb6e0_0038142c(handle3, &frame.f_90);
      }
    }
    handle2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_3, frame.f_54)->f_14_ptr) + (offset * 4);
    if (((void *) handle2) != frame.f_50)
    {
      gen_callee_1a9d02_00257ad8(handle2, GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_2, frame.f_50[0]));
    }
    gen_callee_3403e7_002579ec(frame.f_50);
    offset = offset + 1;
  }

  if (((void *) GT_LOAD_P(s32, frame.f_38)) != (&frame.f_54))
  {
    gen_callee_05ffee_00257ad8(GT_LOAD_P(s32, frame.f_38), GT_LOAD_P(GenObj_sg2_c1_GenObjNest_0003ecb8_3, frame.f_54));
  }
  return gen_callee_3403e7_002579ec(&frame.f_54);
}
