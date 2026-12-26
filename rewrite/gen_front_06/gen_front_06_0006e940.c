/* GT PSP EBOOT 0x0006e940 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_06_arg0_c76783 *gen_front_06_0006e940(GenObj_front_06_arg0_c76783 *object, GenObj_front_06_arg1_375a86 *value2)
{
  GenFrame_0006e940 frame;
  GenObj_front_06_0006e940_ptr *entry;
  u32 state;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  entry = gen_callee_7b5d35_00067920(value2->f_8, gen_tbl_0049b8a0, 0);
  state = GT_LOAD_P(GenObj_front_06_GenObjNest_0006e940_1, value2->f_5c)->f_10;
  if ((state < 2) && (entry == 0))
  {
    object->f_0 = GenBitsF32((u32) 0);
  }
  else
  {
    if (state == 2)
    {
      fvalue = value2->f_2c;
      fvalue3 = value2->f_30;
      object->f_8 = value2->f_34;
      object->f_0 = fvalue;
      object->f_4 = fvalue3;
      goto label_1;
    }
    if (((s32) state) < 3)
    {
      if ((-1) < ((s32) state))
      {
        GT_LOAD_FN(GenVfn_0006e940_1, GT_LOAD_P(GenVt_0006e940_ptr, entry->f_0)->f_28)(entry, &frame.f_60, gen_str_0049b8a4);
        object->f_4 = GenBitsF32((u32) frame.f_2c);
        object->f_0 = GenBitsF32((u32) frame.f_30);
        object->f_8 = GenBitsF32((u32) frame.f_28);
        goto label_1;
      }
      object->f_0 = GenBitsF32((u32) 0);
    }
    else
    {
      if (state == 3)
      {
        fvalue3 = value2->f_30;
        fvalue = value2->f_2c;
        object->f_8 = value2->f_34;
        object->f_0 = fvalue;
        object->f_4 = fvalue3;
        frame.f_58 = value2->f_28;
        frame.f_5c = value2->f_24;
        frame.f_60 = value2->f_20;
        gen_callee_f13ed3_00346a68(object, object, &frame.f_60);
        fvalue4 = GT_LOAD_P(GenObj_front_06_GenObjNest_0006e940_1, value2->f_5c)->f_14;
        fvalue2 = (float) gen_callee_5996a8_00346720(object);
        gen_callee_5bf273_003465e8(GenDivF(fvalue4, GenSqrtF(fvalue2)), object);
        gen_callee_dd9125_00346a34(object, object, &frame.f_60);
        goto label_1;
      }
      object->f_0 = GenBitsF32((u32) 0);
    }
  }
  object->f_4 = GenBitsF32((u32) 0);
  object->f_8 = GenBitsF32((u32) 0);
  label_1:
  gen_callee_1c1c13_00346a34(object, object, ((void *) GT_LOAD_P(GenObj_front_06_GenObjNest_0006e940_1, value2->f_5c)) + 0x18);

  return object;
}
