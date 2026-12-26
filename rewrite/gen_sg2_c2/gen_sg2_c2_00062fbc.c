/* GT PSP EBOOT 0x00062fbc - leaf helper */
#include "gen_sg2_c2.h"

void gen_sg2_c2_00062fbc(float fvalue, GenObj_sg2_c2_arg1_9fa97a *value2)
{
  GenFrame_00062fbc frame;
  GenObj_sg2_c2_00062fbc_obj1 *view;
  u32 *clock_slot;
  u32 clock_word;
  float step;
  float scale;
  float level;
  gen_callee_55ddcb_000d376c(GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062fbc_1, value2->f_5ac), 0);
  step = 0.0f;
  if (GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062fbc_1, value2->f_5ac)->f_5b6 == '\0')
  {
    step = 0.016683351f;
    if (gen_callee_905153_00062960(value2) != 0)
    {
      step = 0.0f;
    }
  }
  scale = 2.0f;
  clock_word = 2;
  if (gen_callee_dbd29c_00329c70() != 0xde)
  {
    clock_word = 1;
    scale = 1.0f;
  }
  clock_slot = GT_LOAD_P(void, gen_ptr_004fbaac) + 0x18;
  *clock_slot = clock_word;
  frame.f_50[0] = GenMulF(step, scale);
  frame.f_50[3] = GenBitsF32(clock_word);
  frame.f_50[1] = 0.0f;
  frame.f_50[2] = 0.0f;
  frame.f_40 = 0;
  gen_callee_972eb5_0005c890(value2);
  gen_callee_43adab_000ddc04(GT_LOAD_P(GenObj_sg2_c2_GenObjNest_00062fbc_1, value2->f_5ac), frame.f_50);
  gen_callee_da3858_0005d6a8(value2);
  frame.f_3c = value2->f_3f98_u32;
  frame.f_34 = 0;
  GT_STORE_P(frame.f_38 , (void *) frame.f_50);
  view = GT_LOAD_P(void, value2->f_90);
  GT_LOAD_FN(GenVfn_00062fbc_1, GT_LOAD_P(GenVt_00062fbc_obj1, view->f_0)->f_30)(view, &frame.f_3c, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x90))));
  view = GT_LOAD_P(void, value2->f_90);
  GT_LOAD_FN(GenVfn_00062fbc_2, GT_LOAD_P(GenVt_00062fbc_obj1, view->f_0)->f_14)(view);
  gen_callee_20995d_00061ff4(((void *) value2) + 0x3f58);
  gen_callee_9cedb5_00062df8(fvalue, value2);
  if (value2->f_3fb9 == '\0')
  {
    level = GenNegF(value2->f_3fbc);
  }
  else
  {
    level = value2->f_3fbc;
  }
  level = GenAddF(value2->f_3fc4, GenMulF(level, fvalue));
  if (level < 0.0f)
  {
    level = 0.0f;
  }
  else
    if (!(level < 1.0f))
  {
    level = 1.0f;
  }
  value2->f_3fc0 = level;
  value2->f_3fc4 = level;
  if (value2->f_3f98 != 0)
  {
    gen_callee_6ad1bb_002b46b8(value2->f_3f98_u32, fvalue);
  }
  return;
}
