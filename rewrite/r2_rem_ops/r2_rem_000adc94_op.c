/* GT PSP EBOOT 0x000adc94 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000adc94_op(GenObj_rem_arg0_d137d0 *object, GenObj_rem_arg1_763835 *object2)
{
  GenFrame_000adc94 frame;
  s32 state;
  GenObj_rem_000adc94_ptr *entry;
  s32 state2;
  GenObj_rem_000adc94_ptr2 *entry2;
  s32 offset;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  if (object != 0)
  {
    state = GT_LOAD_FN(GenVfn_000adc94_1, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_8)(object, object2);
    if (state == 0)
    {
      return 0;
    }
    if (object2 == 0)
    {
      return 0;
    }
    entry = (void *) GT_LOAD_FN(GenVfn_000adc94_2, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_20)(object, 0);
    state = GT_LOAD_FN(GenVfn_000adc94_4, GT_LOAD_P(GenVt_000adc94_object2, object2->f_0)->f_8)(object2);
    if (entry != 0)
    {
      if (state < 1)
      {
        return 0;
      }
      state2 = GT_LOAD_FN(GenVfn_000adc94_3, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_18)(object, 9);
      if (state2 == 0)
      {
        return 0;
      }
      state2 = GT_LOAD_FN(GenVfn_000adc94_3, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_18)(object, 8);
      if (state2 != 0)
      {
        if (2 < state)
        {
          state = 2;
        }
        offset = 0;
        (void) state2;
        do
        {
          state2 = GT_LOAD_FN(GenVfn_000adc94_5, GT_LOAD_P(GenVt_000adc94_object2, object2->f_0)->f_10)(object2, offset, &frame.f_b0);
          offset = offset + 1;
          if (state2 != 0)
          {
            frame.f_98 = frame.f_b0;
            frame.f_90 = frame.f_a8;
            frame.f_a0 = 0;
            frame.f_9c = 0;
            frame.f_94 = frame.f_ac;
            frame.f_78 = gt_fpu_bits(GT_LOAD_FN(GenVfn_000adc94_6, GT_LOAD_P(GenVt_000adc94_ptr, entry->f_0)->f_8)(entry, &frame.f_a0));
            frame.f_5c = GenNegF(frame.f_a8);
            frame.f_60 = frame.f_b0;
            frame.f_58 = frame.f_ac;
            frame.f_a8 = frame.f_ac;
            frame.f_80 = 9;
            frame.f_88 = 1;
            frame.f_84 = 0;
            frame.f_7c = 0;
            frame.f_74 = 0;
            frame.f_ac = frame.f_5c;
            entry2 = (void *) GT_LOAD_FN(GenVfn_000adc94_2, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_1c)(object, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
            GT_LOAD_FN(GenVfn_000adc94_7, GT_LOAD_P(GenVt_000adc94_ptr2, entry2->f_0)->f_8)(entry2, object, &frame.f_88);
            fvalue = frame.f_60;
            frame.f_80 = 8;
            fvalue2 = frame.f_5c;
            entry2 = (void *) GT_LOAD_FN(GenVfn_000adc94_2, GT_LOAD_P(GenVt_000adc94_object, object->f_0)->f_1c)(object, 0);
            GT_LOAD_FN(GenVfn_000adc94_7, GT_LOAD_P(GenVt_000adc94_ptr2, entry2->f_0)->f_8)(entry2, object, &frame.f_88);
            fvalue3 = GenSubF(frame.f_60, fvalue);
            fvalue4 = GenSubF(frame.f_5c, fvalue2);
            fvalue = GenAddF(GenMulF(fvalue3, GenSubF(frame.f_b0, fvalue)), GenMulF(fvalue4, GenSubF(frame.f_ac, fvalue2)));
            fvalue2 = GenAddF(GenMulF(fvalue3, GenSubF(frame.f_b0, frame.f_60)), GenMulF(fvalue4, GenSubF(frame.f_ac, frame.f_5c)));
            if (fvalue < 0.0f)
            {
              if (GenAddF(GenMulF(fvalue3, fvalue3), GenMulF(fvalue4, fvalue4)) < GenMulF(fvalue, fvalue))
              {
                return 1;
              }
            }
            else
              if ((0.0f < fvalue2) && (GenAddF(GenMulF(fvalue3, fvalue3), GenMulF(fvalue4, fvalue4)) < GenMulF(fvalue2, fvalue2)))
            {
              return 1;
            }
          }
          if (state == offset)
          {
            return 0;
          }
          (void) state2;
        }
        while (1);
      }
    }
  }
  return 0;
}
