/* GT PSP EBOOT 0x00009c94 - leaf helper */
#include "gen_sg2_chunk1.h"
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

void gen_sg2_chunk1_00009c94(GenObj_sg2_chunk1_arg0_538a2b *value, s32 value2)
{
  GenObj_sg2_chunk1_00009c94_tmp *entry;
  GenObj_sg2_chunk1_00009c94_ptr *entry2;
  GenObj_sg2_chunk1_arg0_538a2b *entry3;
  s32 offset;
  s32 idx;
  GenObj_sg2_chunk1_00009c94_tmp *state;
  if (9 < value2)
  {
    return;
  }
  offset = 0;
  idx = 0x2e;
  if ((-1) < value2)
  {
    offset = value2 * 3;
    idx = value2 + 0x2e;
  }
  state = GT_LOAD_P(GenObj_sg2_chunk1_00009c94_tmp, *((GT_PTR32(GenObj_sg2_chunk1_00009c94_tmp) *) (((u8 *) value) + (idx * 4) + 0x24)));
  entry3 = (GenObj_sg2_chunk1_arg0_538a2b *) (((u8 *) value) + ((offset + 5) * 4));
  state->f_e0 = state->f_e0 | 0x4000;
  entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, entry3->f_180);
  if (!((((float) entry2->f_90)) <= (0.0f)))
  {
    state = GT_LOAD_FN(GenVfn_00009c94_1, GT_LOAD_P(GenVt_00009c94_ptr, entry2->f_0)->f_1a4)(entry2, value2);
    if (state == 0)
    {
      return;
    }
    entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, entry3->f_180);
  }
  GT_LOAD_FN(GenVfn_00009c94_2, GT_LOAD_P(GenVt_00009c94_ptr, entry2->f_0)->f_1a8)(entry2, 0);
  entry = (GenObj_sg2_chunk1_00009c94_tmp *) (((u8 *) value) + ((offset + 6) * 4));
  gen_callee_7cd456_0020b0cc(GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, entry3->f_180), 0, 0.0f);
  entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, entry->f_180);
  GT_LOAD_FN(GenVfn_00009c94_2, GT_LOAD_P(GenVt_00009c94_ptr, entry2->f_0)->f_1a8)(entry2, 0);
  value = (GenObj_sg2_chunk1_arg0_538a2b *) (((u8 *) value) + ((offset + 7) * 4));
  gen_callee_7cd456_0020b0cc(GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, entry->f_180), 0, 0.0f);
  entry2 = GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, value->f_180);
  GT_LOAD_FN(GenVfn_00009c94_2, GT_LOAD_P(GenVt_00009c94_ptr, entry2->f_0)->f_1a8)(entry2, 0);
  gen_callee_7cd456_0020b0cc(GT_LOAD_P(GenObj_sg2_chunk1_00009c94_ptr, value->f_180), 0, 0.0f);
  return;
}
