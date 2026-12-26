/* GT PSP EBOOT 0x000c8bcc - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000c8bcc_op(GenObj_rem_arg0_472196 *value, GenObj_rem_arg1_13367d *object2, void *value3)
{
  GenFrame_000c8bcc frame;
  GenObj_rem_000c8bcc_ptr *entry;
  GenObj_rem_000c8bcc_ptr2 *entry2;
  float fvalue;
  u32 result;
  u32 *handle;
  s32 offset;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  u64 result2;
  entry = (void *) GT_LOAD_FN(GenVfn_000c8bcc_2, GT_LOAD_P(GenVt_000c8bcc_object2, object2->f_0)->f_18)(object2, value->f_2c, value3);
  entry2 = (void *) GT_LOAD_FN(GenVfn_000c8bcc_2, GT_LOAD_P(GenVt_000c8bcc_object2, object2->f_0)->f_1c)(object2, value->f_2c, 0);
  if ((entry2 != 0) && (entry != 0))
  {
    fvalue2 = (float) GT_LOAD_FN(GenVfn_000c8bcc_1, GT_LOAD_P(GenVt_000c8bcc_obj1, ((GenObj_rem_000c8bcc_obj1 *) GT_LOAD_P(void, value->f_63c))->f_0)->f_14)(((GenObj_rem_000c8bcc_obj1 *) GT_LOAD_P(void, value->f_63c)));
    fvalue3 = (float) GT_LOAD_FN(GenVfn_000c8bcc_3, GT_LOAD_P(GenVt_000c8bcc_ptr, entry->f_0)->f_50)(entry);
    value->f_5d8 = 0x23;
    value->f_5dc = 0;
    value->f_5e0 = GenAddF(fvalue3, GenMulF(value->f_608, 35.0f));
    value->f_5e4 = GenAddF(fvalue3, GenMulF(value->f_608, -0.0f));
    value->f_5e8 = fvalue3;
    gen_callee_5d45ee_000c7eb0(value);
    value->f_5f8 = 0;
    value->f_5fc = 0;
    GT_LOAD_FN(GenVfn_000c8bcc_4, GT_LOAD_P(GenVt_000c8bcc_ptr2, entry2->f_0)->f_10)(entry2, frame.f_40);
    for (fvalue4 = GenSubF(fvalue3, GenMulF(value->f_608, 0.0f)); fvalue2 <= fvalue4; fvalue4 = GenSubF(fvalue4, fvalue2))
    {
    }

    if (fvalue4 < 0.0f)
    {
      do
      {
        fvalue4 = GenAddF(fvalue4, fvalue2);
      }
      while (fvalue4 < 0.0f);
      fvalue = GenBitsF32((u32) value->f_30);
    }
    else
    {
      fvalue = GenBitsF32((u32) value->f_30);
    }
    result2 = gen_callee_6ec835_000c8988(fvalue4, gt_fpu_from_bits(frame.f_3c), value, gt_fpu_bits(fvalue), 0, 0, value->f_5f8, value->f_5fc, value3);
    fvalue = value->f_3c;
    offset = 1;
    value->f_5f8_u64 = result2;
    value->f_5f0 = 0;
    handle = (void *) (&value->f_64);
    value->f_5f4 = 0;
    do
    {
      for (fvalue4 = GenAddF(fvalue3, GenMulF(value->f_608, gt_fpu_cvt_s_w(offset))); fvalue2 <= fvalue4; fvalue4 = GenSubF(fvalue4, fvalue2))
      {
      }

      if (fvalue4 < 0.0f)
      {
        do
        {
          fvalue4 = GenAddF(fvalue4, fvalue2);
        }
        while (fvalue4 < 0.0f);
        result = value->f_30;
      }
      else
      {
        result = value->f_30;
      }
      result2 = gen_callee_fa0036_000c8988(fvalue4, fvalue, value, result, 0, offset, value->f_5f0, value->f_5f4, value3);
      offset = offset + 1;
      value->f_5f0_u64 = result2;
      fvalue = gt_fpu_from_bits(*handle);
      handle = ((u32 *)(void *)(((u8 *)(handle)) + (40)));
    }
    while (offset != 0x24);
    value->f_635 = 1;
  }
  return;
}
