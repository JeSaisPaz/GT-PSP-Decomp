/* GT PSP EBOOT 0x0000b7e0 - leaf helper */
#include "gen_sg2_c1.h"
#include "../include/gt_fpu.h"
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

void fn_str_big_cheer_0000b7e0(GenObj_sg2_c1_arg0_aa5ed0 *value, GenObj_sg2_c1_arg1_d7ebaa *value2)
{
  GenObj_sg2_c1_0000b7e0_tmp *entry;
  GenObj_sg2_c1_0000b7e0_ptr *entry2;
  s8 *handle;
  float fvalue;
  void *handle2;
  s32 offset;
  u8 *handle3;
  offset = 0;
  GT_LOAD_FN(GenVfn_0000b7e0_1, GT_LOAD_P(GenVt_0000b7e0_obj1, ((GenObj_sg2_c1_0000b7e0_obj1 *) GT_LOAD_P(s32, value->f_18c))->f_0)->f_1a8)(GT_LOAD_P(s32, value->f_18c), 0);
  gen_callee_402ebf_0020b0cc(GT_LOAD_P(s32, value->f_18c), 0, 0.0f);
  GT_LOAD_FN(GenVfn_0000b7e0_1, GT_LOAD_P(GenVt_0000b7e0_obj2, ((GenObj_sg2_c1_0000b7e0_obj2 *) GT_LOAD_P(s32, value->f_190))->f_0)->f_1a8)(GT_LOAD_P(s32, value->f_190), 0);
  gen_callee_402ebf_0020b0cc(GT_LOAD_P(s32, value->f_190), 0, 0.0f);
  fvalue = GenBitsF32((u32) value->f_d4);
  gen_callee_93fe10_001d75cc(value->f_d0, value->f_23c + 0xc0);
  gen_callee_8cc751_001d75cc(gt_fpu_bits(fvalue), value->f_23c + 0xc0);
  entry2 = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_ptr, value->f_180);
  entry = (void *) value;
  while (1)
  {
    offset = offset + 1;
    GT_LOAD_FN(GenVfn_0000b7e0_1, GT_LOAD_P(GenVt_0000b7e0_ptr, entry2->f_0)->f_1a8)(entry2, 1);
    gen_callee_402ebf_0020b0cc(GT_LOAD_P(s32, entry->f_180), 0, 0.0f);
    if (offset == 3)
      break;
    entry2 = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_ptr, entry->f_184);
    entry = ((void *) entry) + 4;
  }

  value->f_26c = value2->f_8c;
  offset = gt_fpu_trunc_w(GenMulF(value2->f_b0, 10.0f));
  handle3 = (u8 *) 9;
  do
  {
    handle2 = ((void *) handle3) + (-1);
    gen_callee_41d3cc_00009bcc(value, handle3);
    handle3 = handle2;
  }
  while (((u32)(__INTPTR_TYPE__) handle2) != (-1));
  if (offset < 1)
  {
    entry = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_tmp, value2->f_ac);
  }
  else
  {
    entry = 0;
    do
    {
      handle2 = ((void *) entry) + 1;
      gen_callee_aff45d_00009c94(value, entry);
      entry = handle2;
    }
    while (((u32) offset) != ((u32)(__INTPTR_TYPE__) handle2));
    entry = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_tmp, value2->f_ac);
  }
  if (entry == 0)
  {
    gen_callee_584903_002b84c4(0.0f, 1.0f, value->f_2d4, gen_str_00494778, 0x7fffffff);
    entry = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_tmp, value2->f_ac);
  }
  else
  {
    gen_callee_584903_002b84c4(0.0f, 1.0f, value->f_2d4, gen_str_00494788, 0x7fffffff);
    entry = GT_LOAD_P(GenObj_sg2_c1_0000b7e0_tmp, value2->f_ac);
  }
  if (entry == ((void *) 2))
  {
    fvalue = value->f_2d4;
    handle = (void *) gen_str_004947a4;
    goto label_1;
  }
  if (((s32) (((u32)(__INTPTR_TYPE__) entry))) < 3)
  {
    fvalue = value->f_2d4;
    if (entry == ((void *) 1))
    {
      handle = (void *) gen_str_004947ac;
      goto label_1;
    }
  }
  else
  {
    if (entry == ((void *) 3))
    {
      fvalue = value->f_2d4;
      handle = (void *) gen_str_0049479c;
      goto label_1;
    }
    fvalue = value->f_2d4;
    if (entry == ((void *) 4))
    {
      handle = (void *) gen_str_00494790;
      goto label_1;
    }
  }
  handle = (void *) gen_str_004947b4;
  label_1:
  gen_callee_c724c8_002b84c4(0.0f, 1.0f, fvalue, handle, 0x7fffffff);

  return;
}
