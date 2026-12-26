/* GT PSP EBOOT 0x000780a8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000780a8(GenObj_front_06_arg0_765147 *value, GenObj_front_06_arg1_1d3363 *value2)
{
  u32 result;
  u32 result2;
  u32 word;
  s32 state;
  u32 *handle;
  s32 offset;
  float *handle2;
  GenObj_front_06_000780a8_tmp6 *entry;
  u32 offset2;
  s32 offset3;
  u32 result3;
  u32 state2;
  float fvalue;
  float fvalue2;
  u32 result4;
  float fvalue3;
  result3 = GT_LOAD_P(GenObj_front_06_GenObjNest_000780a8_1, value2->f_60)->f_f0;
  result = gen_callee_4de8bc_0031d590(result3, 0);
  fvalue2 = gen_callee_9a5896_00077f80(result, 0x7f, 0x7f, 0x28);
  value->f_8 = fvalue2;
  result4 = gen_callee_4de8bc_0031d590(result3, 1);
  fvalue3 = gen_callee_9a5896_00077f80(result4, 0x7f, 0x7f, 0x28);
  value->f_c = fvalue3;
  state2 = value->f_18;
  result2 = gen_callee_a9b2dc_0031d4d8(GT_LOAD_P(GenObj_front_06_GenObjNest_000780a8_1, value2->f_60)->f_f4, 0);
  state2 = state2 ^ result2;
  offset2 = result2 & state2;
  value->f_20 = state2 & (~result2);
  handle = gen_arru32_0048583c;
  value->f_18 = result2;
  value->f_1c = offset2;
  value->f_24 = 0;
  entry = (void *) value;
  do
  {
    state2 = (*handle) & result2;
    if ((offset2 & (*handle)) == 0)
    {
      if ((state2 != 0) && ((offset = entry->f_28 + (-1), entry->f_28 = offset, offset < 1)))
      {
        word = value->f_24;
        entry->f_28_u32 = 9;
        value->f_24 = word | state2;
      }
    }
    else
    {
      word = value->f_24;
      entry->f_28_u32 = 0x1c;
      value->f_24 = word | state2;
    }
    handle = ((void *) handle) + 4;
    entry = ((void *) entry) + 4;
  }
  while (handle != gen_arru32_00485848);
  offset2 = 4;
  entry = (void *) value;
  do
  {
    state2 = offset2 & 0x1f;
    offset2 = offset2 + 1;
    offset = 0;
    if (((result2 & (1 << state2)) != 0) && ((offset = entry->f_34 + 1, 0x3c < offset)))
    {
      offset = 0x3c;
    }
    entry->f_34 = offset;
    entry = ((void *) entry) + 4;
  }
  while (offset2 != 8);
  offset3 = 0;
  offset = value->f_40;
  entry = (void *) value;
  while (1)
  {
    state = 1;
    if (offset3 == 0)
    {
      state = -1;
    }
    state = state * (offset - entry->f_38);
    value->f_10 = 0;
    handle2 = (void *) (&value->f_10);
    offset3 = offset3 + 1;
    value = ((void *) value) + 4;
    if (state != 0)
    {
      fvalue = GenMulF(GenDivF((float) state, 60.0f), GenDivF((float) state, 60.0f));
      if (fvalue < 0.25f)
      {
        fvalue = 0.25f;
      }
      if (state < 0)
      {
        fvalue = GenMulF(fvalue, -1.0f);
      }
      else
      {
        fvalue = GenMulF(fvalue, 1.0f);
      }
      *handle2 = fvalue;
    }
    if (offset3 == 2)
      break;
    offset = entry->f_3c;
    entry = ((void *) entry) + (-4);
  }

  return;
}
