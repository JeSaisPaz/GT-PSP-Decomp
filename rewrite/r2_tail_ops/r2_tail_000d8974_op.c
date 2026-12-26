/* GT PSP EBOOT 0x000d8974 - adapted operation */
#include "r2_tail_ops.h"

void r2_tail_000d8974_op(u8 *arg, s32 arg_b)
{
  GenFrame_000d8974 frame;
  u32 slot;
  s16 slot_b;
  u8 slot_c;
  u32 slot_d;
  s32 index;
  s32 index_b;
  s32 status;
  s32 index_c;
  s32 index_d;
  void *ref;
  u32 idx_i;
  s16 *ref_b;
  u32 index_e;
  s32 outcome;
  s32 outcome_b;
  /* EBOOT leaves unwritten stack bytes in this frame array; 0 matches the allowed deterministic choice. */
  for (index_e = 0; index_e < 4; index_e++) frame.f_50[index_e] = 0;
  if (arg_b != 0)
  {
    frame.f_3c = ((arg_b == 2) || (arg_b == 4)) ^ 1;
    index = r2_fn_b_000d5f80(arg);
    ref_b = frame.f_50;
    for (idx_i = 0; ((s32) (__INTPTR_TYPE__) idx_i) < ((s32) (__INTPTR_TYPE__) index); idx_i = idx_i + 1)
    {
      *ref_b = (s16) idx_i;
      ref_b = (((void *)( ref_b))) + 2;
    }

    index = 0;
    ref = (void *) (arg + 4);
    GT_STORE_P(frame.f_40 , ((void *)( frame.f_50)));
    while (1)
    {
      index_d = r2_fn_b_000d5f80(arg);
      if ((index_d - 1) <= index)
        break;
      outcome_b = ((s32)( GT_LOAD_P(GenObj_t17_GenObjNest_000d8974_1, frame.f_40)->f_0));
      index_d = r2_fn_p_000d6a64(arg, outcome_b);
      index_b = r2_fn_000d0d14(ref, outcome_b);
      if (0 < index_b)
      {
        index_d = index_d + (index_b * 1000);
      }
      index_b = r2_fn_p_000d890c(arg, outcome_b);
      if (index_b == 0)
      {
        index_d = index_d + 1000000;
      }
      else
        if (index_b == 3)
      {
        index_d = index_d + 2000000;
      }
      index = index + 1;
      ref_b = (((void *)( frame.f_50))) + (index * 2);
      index_b = index;
      while (index_c = r2_fn_b_000d5f80(arg), index_b < index_c)
      {
        slot_b = *ref_b;
        outcome = ((s32)( slot_b));
        index_c = r2_fn_p_000d6a64(arg, outcome);
        status = r2_fn_000d0d14(ref, outcome);
        if (0 < status)
        {
          index_c = index_c + (status * 1000);
        }
        status = r2_fn_p_000d890c(arg, outcome);
        if (status == 0)
        {
          index_c = index_c + 1000000;
        }
        else
          if (status == 3)
        {
          index_c = index_c + 2000000;
        }
        index_b = index_b + 1;
        if ((index_d != index_c) && (frame.f_3c != (index_d < index_c)))
        {
          GT_LOAD_P(GenObj_t17_GenObjNest_000d8974_1, frame.f_40)->f_0 = slot_b;
          *ref_b = ((s16)( outcome_b));
          index_d = index_c;
          outcome_b = outcome;
        }
        ref_b = (((void *)( ref_b))) + 2;
      }

      GT_STORE_P(frame.f_40 , (((void *)( GT_LOAD_P(GenObj_t17_GenObjNest_000d8974_1, frame.f_40)))) + 2);
    }

    index_e = 0;
    ref_b = frame.f_50;
    while (1)
    {
      index = r2_fn_b_000d5f80(arg);
      slot_c = index <= (((s32)( index_e)));
      slot = index_e & 0xff;
      slot_d = index_e >> 8;
      index_e = index_e + 1;
      if (slot_c)
        break;
      frame.f_48[*ref_b] = (((u16)( (slot << 8)))) | ((((u16)( slot_d))) & 0xff);
      ref_b = (((void *)( ref_b))) + 2;
    }

    r2_fn_000d0d48(ref, frame.f_48);
  }
  return;
}
