/* GT PSP EBOOT 0x000b831c - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000b831c_op(GenObj_rem_arg0_29cc07 *object)
{
  s8 state;
  s32 state2;
  s32 state3;
  GenObj_rem_000b831c_tmp3 *entry;
  float fvalue;
  entry = GT_LOAD_P(GenObj_rem_000b831c_tmp3, object->f_24);
  state = ((u8) entry->f_a5);
  if ((state == '\x03') || (state == '\t'))
  {
    label_1:
    fvalue = 5.0f;

  }
  else
  {
    if (state == '\x04')
    {
      if (entry->f_14 != '\0')
      {
        if (8.333334f <= GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_1, object->f_8)->f_6c4)
        {
          return 10.0f;
        }
        goto label_1;
      }
      state = ((u8) entry->f_f);
    }
    else
    {
      state = ((u8) entry->f_f);
    }
    if (state == '\0')
    {
      state = GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18)->f_95;
      if (entry->f_6d != '\0')
      {
        label_2:
        if (state == '\0')
        {
          fvalue = (float) gen_callee_000b7704(GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_1, object->f_8)->f_6c4, GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18));
          return fvalue;
        }

        fvalue = (float) gen_callee_000b7780(GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_1, object->f_8)->f_6c4, GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18));
        return fvalue;
      }
      if (state == '\0')
      {
        fvalue = (float) gen_callee_000b7704(GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_1, object->f_8)->f_6c4, GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18));
      }
      else
      {
        fvalue = (float) gen_callee_000b7780(GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_1, object->f_8)->f_6c4, GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18));
      }
      state3 = entry->f_8;
      state2 = 30000;
      if (state3 < 0x7531)
      {
        if (state3 < 0)
        {
          state2 = 0;
        }
        else
        {
          state2 = state3;
        }
      }
      if (((u8) entry->f_e) == '\0')
      {
        if ((0 < state2) && ((state2 = 5000 - (state2 / 3), 0 < state2)))
        {
          fvalue = fvalue + ((((float) state2) * 200.0f) / 5000.0f);
        }
      }
      else
        if ((0 < state2) && ((state2 = 2000 - (state2 / 3), 0 < state2)))
      {
        fvalue = fvalue + ((((float) state2) * 40.0f) / 2000.0f);
      }
      if ((entry->f_52 != '\0') && ((state2 = gen_callee_000ada18(gt_ptr_from_u32(object->f_0)), state2 == 0)))
      {
        fvalue = fvalue + (((float) entry->f_52) * 0.33366668f);
      }
    }
    else
    {
      fvalue = 10.0f;
      if (state != '\x01')
      {
        state = GT_LOAD_P(GenObj_rem_GenObjNest_000b831c_2, object->f_18)->f_95;
        goto label_2;
      }
    }
  }
  return fvalue;
}
