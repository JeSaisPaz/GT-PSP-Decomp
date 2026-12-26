/* GT PSP EBOOT 0x0007fb7c - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_0007fb7c(GenObj_sg2_b4_arg0_367d7c *value, GenObj_sg2_b4_arg1_7dbade *object2)
{
  GenFrame_0007fb7c frame;
  GenObj_sg2_b4_0007fb7c_tmp *entry;
  void *handle;
  GenObj_sg2_b4_0007fb7c_ptr *entry2;
  GenObj_sg2_b4_0007fb7c_ptr2 *entry3;
  float fvalue;
  void *handle2;
  entry3 = (void *) (&value->f_c);
  handle2 = gen_callee_6680e7_0007d9d0(GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr2, value->f_c), value->f_8);
  if ((handle2 != 0) && (((u8) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_0007fb7c_1, value->f_4)->f_20) != '\0'))
  {
    handle = gen_callee_c35605_000669a0(GT_LOAD_P(GenObj_sg2_b4_GenObjNest_0007fb7c_1, value->f_4), 5);
    gen_callee_8a1ba6_0007fae0(GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr2, value->f_c), handle);
    entry2 = gen_callee_bd0c14_00067080(value->f_8);
    handle2 = (void *) GT_LOAD_FN(GenVfn_0007fb7c_1, GT_LOAD_P(GenVt_0007fb7c_ptr, entry2->f_0)->f_28)(entry2, GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr2, value->f_c)->f_16f0, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0xc))));
    if (handle2 != 0)
    {
      gen_callee_e70f80_0009b3a8((GenObj_sg2_b4_GenObjNest_0007fb7c_2 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr2, value->f_c)) + 304), handle2, 1);
    }
    gen_callee_dacdc9_0007e558(GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr2, value->f_c));
    handle2 = gen_callee_c35605_000669a0(GT_LOAD_P(GenObj_sg2_b4_GenObjNest_0007fb7c_1, value->f_4), 4);
    if (handle2 == 0)
    {
      gen_callee_ca6122_0034a648(frame.f_f0);
      entry = (void *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0);
    }
    else
    {
      handle = gen_callee_3399da_0006c3ac(handle2);
      gen_callee_20c686_0034a9e0(frame.f_f0, handle);
      entry = (void *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0);
    }
    gen_callee_a134fa_0034a9d4(frame.f_f0, entry);
    entry = (void *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0);
    gen_callee_968788_00347114(gt_fpu_from_bits(entry->f_140), gt_fpu_from_bits(entry->f_144), gt_fpu_from_bits(entry->f_148), ((void *) entry) + 0x130, frame.f_b0);
    gen_callee_9ea4ff_0007ee34(frame.f_70, frame.f_b0, (GenObj_sg2_b4_GenObjNest_0007fb7c_3 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)) + 0x164));
    gen_callee_a134fa_0034a9d4(frame.f_70, frame.f_f0);
    gen_callee_dcae5e_0007e2cc(&frame.f_120, frame.f_70);
    entry = (void *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0);
    entry->f_164 = frame.f_120;
    entry->f_168 = frame.f_11c;
    entry->f_16c = frame.f_118;
    entry->f_170 = frame.f_114;
    if (frame.f_e8 < (-1.0f))
    {
      frame.f_e8 = -1.0f;
    }
    if (1.0f < frame.f_e8)
    {
      frame.f_e8 = 1.0f;
    }
    gen_callee_49ebd4_0034b5e0(frame.f_150, frame.f_f0);
    entry = (void *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0);
    frame.f_130 = entry->f_140;
    frame.f_12c = entry->f_144;
    frame.f_128 = entry->f_148;
    frame.f_140 = frame.f_c0;
    frame.f_13c = frame.f_bc;
    frame.f_138 = frame.f_b8;
    frame.f_134 = frame.f_b4;
    frame.f_124 = 0;
    gen_callee_75ed1a_00347af8(frame.f_150, &frame.f_130);
    gen_callee_29d606_00346890(&frame.f_130, &frame.f_130, &frame.f_140);
    gen_callee_8dc927_00347864((GenObj_sg2_b4_GenObjNest_0007fb7c_3 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)) + 304), frame.f_150);
    GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)->f_140 = frame.f_130;
    GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)->f_144 = frame.f_12c;
    GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)->f_148 = frame.f_128;
    if (GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)->f_4c != 0)
    {
      fvalue = (float) GT_LOAD_FN(GenVfn_0007fb7c_3, GT_LOAD_P(GenVt_0007fb7c_object2, object2->f_0)->f_1c)(object2);
      frame.f_104 = (float) gen_callee_c266cc_000670f8(value->f_8);
      frame.f_104 = GenMulF(fvalue, frame.f_104);
      frame.f_120 = 0;
      frame.f_11c = 0;
      frame.f_118 = 0;
      frame.f_114 = 0;
      frame.f_110 = 0;
      frame.f_10c = 0;
      frame.f_108 = 0;
      frame.f_100 = 0;
      frame.f_fc = 0;
      frame.f_fb = 0;
      entry2 = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)->f_4c_ptr);
      GT_LOAD_FN(GenVfn_0007fb7c_2, GT_LOAD_P(GenVt_0007fb7c_ptr, entry2->f_0)->f_c)(entry2, &frame.f_120, (GenObj_sg2_b4_GenObjNest_0007fb7c_3 *) (((u8 *) GT_LOAD_P(GenObj_sg2_b4_0007fb7c_ptr, entry3->f_0)) + 84));
    }
  }
  return;
}
