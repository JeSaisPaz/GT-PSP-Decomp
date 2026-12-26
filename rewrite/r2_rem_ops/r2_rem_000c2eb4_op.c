/* GT PSP EBOOT 0x000c2eb4 - leaf helper */
#include "r2_rem_ops.h"
#include "../include/gt_fpu.h"

u32 r2_rem_000c2eb4_op(u32 value, GenObj_rem_arg1_35ec14 *object2, GenObj_rem_arg2_5eebbe *object3)
{
  GenFrame_000c2eb4 frame = {0};
  s32 state;
  GenObj_rem_000c2eb4_tmp2 *entry;
  GenObj_rem_000c2eb4_tmp2 *entry2;
  u32 state2;
  void *handle;
  void *handle2;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  (void) value;
  frame.f_50 = 0;
  frame.f_4c = 0;
  if ((object3->f_0 & 2) != 0)
  {
    object3->f_20 = 0xffffffff;
    object3->f_24 = 0xffffffff;
    object3->f_18 = 0xffffffff;
    object3->f_1c = 0xffffffff;
  }
  fvalue = (float) GT_LOAD_FN(GenVfn_000c2eb4_1, GT_LOAD_P(GenVt_000c2eb4_object2, object2->f_0)->f_14)(object2, object2, object3);
  fvalue4 = ((float) object3->f_10) + ((float) object3->f_14);
  if (fvalue4 < 0.0f)
  {
    fvalue4 = fvalue4 + fvalue;
  }
  else
    if (fvalue <= fvalue4)
  {
    fvalue4 = fvalue4 - fvalue;
  }
  gen_callee_000c10b8(frame.f_3c, object2, object3->f_8);
  if ((object3->f_0 & 0x40) == 0)
  {
    state = gen_callee2_000c2b34(fvalue4, frame.f_3c, GT_LOAD_P(void, object3->f_c), &frame.f_50, &frame.f_4c);
  }
  else
  {
    state = gen_callee_000c2cb8(fvalue4, frame.f_3c, GT_LOAD_P(void, object3->f_c), &frame.f_50, &frame.f_4c);
  }
  entry = gen_callee_000c10c4(frame.f_3c, frame.f_4c);
  entry2 = gen_callee_000c10c4(frame.f_3c, frame.f_50);
  state2 = object3->f_0 & 2;
  if ((object3->f_0 & 5) != 0)
  {
    if (state == 2)
    {
      fvalue3 = fvalue4 - entry->f_14;
      fvalue = (fvalue + entry2->f_14) - entry->f_14;
    }
    else
      if (state == 3)
    {
      fvalue3 = fvalue4 - entry->f_14;
      fvalue = entry2->f_14 - entry->f_14;
    }
    else
    {
      if (state != 1)
      {
        return 0xffffffff;
      }
      fvalue3 = (fvalue4 + fvalue) - entry->f_14;
      fvalue = (fvalue + entry2->f_14) - entry->f_14;
    }
    fvalue2 = gen_callee2_000c26e4(fvalue4, fvalue3 / fvalue, fvalue, object2, entry, entry2);
    handle = ((void *) object3) + 0x28;
    handle2 = &frame.f_48;
    if ((object3->f_0 & 1) == 0)
    {
      handle = 0;
    }
    if ((object3->f_0 & 4) == 0)
    {
      handle2 = 0;
    }
    gen_callee2_000c24ac(fvalue2, entry, entry2, handle, handle2);
    state2 = object3->f_0 & 2;
    if ((object3->f_0 & 4) != 0)
    {
      gen_callee2_003458ac(frame.f_48, &frame.f_44, &frame.f_40);
      object3->f_38 = gt_fpu_from_bits(frame.f_40);
      object3->f_34 = -frame.f_44;
      object3->f_3c = 0;
      state2 = object3->f_0 & 2;
    }
  }
  if (state2 != 0)
  {
    state2 = entry->f_3c;
    object3->f_18 = entry->f_38;
    object3->f_1c = state2;
    state2 = entry2->f_3c;
    object3->f_20 = entry2->f_38;
    object3->f_24 = state2;
  }
  return frame.f_4c;
}
