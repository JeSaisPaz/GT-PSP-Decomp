/* GT PSP EBOOT 0x00077980 - leaf helper */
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

void gen_sg2_b4_00077980(GenObj_sg2_b4_arg0_d63668 *object, u32 value2, u32 value3)
{
  GenFrame_00077980 frame;
  s32 offset;
  GenObj_sg2_b4_00077980_ptr *entry;
  GenObj_sg2_b4_00077980_ptr2 *entry2;
  entry2 = (void *) (&object->f_4);
  object->f_2c = value2;
  object->f_30 = value3;
  frame.f_40 = value2;
  frame.f_3c = value3;
  gen_callee_60e1c7_0015f418(&frame.f_38, &frame.f_40);
  object->f_0 = frame.f_38;
  if (((void *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34)) != GT_LOAD_P(void, object->f_4_ptr))
  {
    if (GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34) != 0)
    {
      GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34)->f_4 = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34)->f_4 + 1;
    }
    entry = (void *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, entry2->f_0);
    if (entry == 0)
    {
      label_1:
      GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34));

    }
    else
    {
      offset = entry->f_4;
      entry->f_4 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_00077980_1, GT_LOAD_P(GenVt_00077980_ptr, entry->f_0)->f_8)(entry);
        offset = entry->f_8;
        entry->f_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(GenVfn_00077980_1, GT_LOAD_P(GenVt_00077980_ptr, entry->f_0)->f_c)(entry);
          goto label_1;
        }
        GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34));
      }
      else
      {
        GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_34));
      }
    }
  }
  object->f_8 = frame.f_30;
  entry2 = (void *) (&object->f_c);
  if (((void *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c)) == GT_LOAD_P(void, object->f_c_ptr))
    goto label_2;
  if (GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c) != 0)
  {
    GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c)->f_4 = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c)->f_4 + 1;
  }
  entry = (void *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, entry2->f_0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c));
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_00077980_1, GT_LOAD_P(GenVt_00077980_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c));
      goto label_2;
    }
    GT_LOAD_FN(GenVfn_00077980_1, GT_LOAD_P(GenVt_00077980_ptr, entry->f_0)->f_c)(entry);
  }
  GT_STORE_P(entry2->f_0_ptr1 , GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00077980_1, frame.f_2c));
  label_2:
  gen_callee_8f0a38_0038ad98(&frame.f_38);

  gen_callee_415de1_0007740c(object, 0, 0);
  return;
}
