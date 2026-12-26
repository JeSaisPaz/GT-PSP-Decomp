/* GT PSP EBOOT 0x00062df8 - leaf helper */
#include "gen_sg2_c2.h"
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

void gen_sg2_c2_00062df8(float value_float, GenObj_sg2_c2_arg1_277ae3 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GenFrame_00062df8 frame;
  u32 result;
  s32 state;
  GenObj_sg2_c2_00062df8_ptr *entry;
  GenObj_sg2_c2_00062df8_tmp3 *entry2;
  void *handle;
  u8 *handle2;
  u8 *cursor;
  entry2 = GT_LOAD_P(GenObj_sg2_c2_00062df8_tmp3, value2->f_5ac);
  if (entry2 != 0)
  {
    cursor = (void *) GT_LOAD_P(void, entry2->f_5c8_ptr);
    handle2 = ((void *) value2) + 0x45d4;
    handle = cursor + 0x1c;
    if (entry2->f_5b7 == '\0')
    {
      result = gen_callee_f9cd0c_000f7b70(((void *) value2) + 0x458c);
      gen_callee_56b0fa_00063de8(value2, handle2, handle, result);
    }
    entry2 = ((void *) value2) + 0x4584;
    frame.f_4c = gen_callee_723618_000f81b4(((void *) value2) + 0x458c);
    GT_STORE_P(frame.f_58 , ((void *) value2) + 0x44a0);
    GT_STORE_P(frame.f_54 , ((void *) value2) + 0x44dc);
    GT_STORE_P(frame.f_50 , (GenObj_sg2_c2_arg1_277ae3 *) (((u8 *) value2) + 0x44bc));
    frame.f_48 = 0;
    frame.f_44 = 0;
    frame.f_40 = 0;
    frame.f_38 = 0;
    frame.f_34 = 0;
    frame.f_33 = 0;
    frame.f_3c = value;
    gen_callee_f3dbe8_00085d90(entry2, &frame.f_58, handle2);
    gen_callee_92595e_00085e74(entry2, &frame.f_58, handle2);
    frame.f_60 = value2->f_3f98;
    if (frame.f_60 != 0)
    {
      if (value2->f_3f9c != 0)
      {
        gen_callee_1cdf2d_0010bda4(gt_fpu_from_bits(value), value2->f_3f9c, frame.f_60, handle2, handle);
        frame.f_60 = value2->f_3f98;
      }
      GT_STORE_P(frame.f_5c , handle);
      state = GT_LOAD_FN(GenVfn_00062df8_1, GT_LOAD_P(GenVt_00062df8_obj1, ((GenObj_sg2_c2_00062df8_obj1 *) (cursor + 0x1c))->f_0)->f_8)(handle);
      if (((state == 0) || ((entry = (void *) GT_LOAD_FN(GenVfn_00062df8_2, GT_LOAD_P(GenVt_00062df8_obj1, ((GenObj_sg2_c2_00062df8_obj1 *) (cursor + 0x1c))->f_0)->f_c)(handle, 0, 0), entry == 0))) || ((handle = (void *) GT_LOAD_FN(GenVfn_00062df8_3, GT_LOAD_P(GenVt_00062df8_ptr, entry->f_0)->f_8)(entry), handle == 0)))
      {
        result = 0;
      }
      else
      {
        result = GT_LOAD_FN(GenVfn_00062df8_4, GT_LOAD_P(GenVt_00062df8_ptr, entry->f_0)->f_c)(entry, 0);
      }
      gen_callee_aa0401_00086058(entry2, &frame.f_60, handle2, result);
    }
  }
  return;
}
