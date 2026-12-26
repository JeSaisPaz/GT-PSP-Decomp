/* GT PSP EBOOT 0x000daf1c - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000daf1c_op(GenObj_rem_arg0_a53f71 *value)
{
  u8 word;
  s32 offset;
  s32 state;
  s32 state2;
  GenObj_rem_000daf1c_ptr *entry;
  GenObj_rem_000daf1c_tmp4 *entry2;
  s32 offset2;
  u64 result;
  offset = gen_callee_f73e4b_000d0c9c(((void *) value) + 4);
  word = 0;
  if ((offset != 0) && ((word = 1, value->f_5bc != '\0')))
  {
    word = 0;
  }
  offset = 0;
  offset2 = 0;
  do
  {
    state = gen_callee_7de2b6_000d5f80(value);
    if (state <= offset)
    {
      gen_callee_26fd49_000d98e0(value);
      return;
    }
    entry2 = ((GenObj_rem_000daf1c_tmp4 *)(void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000daf1c_tmp4, value->f_c0))) + (offset2)));
    state2 = entry2->f_1c;
    state = gen_callee_070254_000e48c4(entry2, 0, *((u32 *) (((u8 *) value) + 0x90)), *((u32 *) (((u8 *) value) + 0x94)));
    if (state == 0)
    {
      if ((word && ((state = gen_callee_c51dfd_000d5e58(value), state == 0))) && (entry2->f_4 != 3))
      {
        gen_callee_a875ed_003304e0(((void *) value) + 0xc8);
        if (entry2->f_2b4 != '\0')
        {
          entry2->f_2c8_u32 = 3;
          result = gen_callee_e1e3f1_000d5c24(value, 0, *((u32 *) (((void *) value) + 0x90)), *((u32 *) (((void *) value) + 0x94)));
          entry2->f_2d0_u64 = result;
          entry2->f_2b4_u8 = 0;
        }
        gen_callee_bdf83c_0033057c(((void *) value) + 0xc8);
      }
    }
    else
      if (entry2->f_2c8 == 1)
    {
      state = gen_callee_af3c56_000da24c(value, 0, 0);
      if (state != 0)
      {
        entry = GT_LOAD_P(GenObj_rem_000daf1c_ptr, value->f_5cc);
        if (entry != 0)
        {
          GT_LOAD_FN(GenVfn_000daf1c_1, GT_LOAD_P(GenVt_000daf1c_ptr, entry->f_0)->f_18)(entry, offset);
        }
        state = gen_callee_e3caa3_000e45e8(entry2);
        entry = GT_LOAD_P(GenObj_rem_000daf1c_ptr, value->f_148);
        if (state != 0)
        {
          GT_LOAD_FN(GenVfn_000daf1c_1, GT_LOAD_P(GenVt_000daf1c_ptr, entry->f_0)->f_38)(entry, offset);
          entry = GT_LOAD_P(GenObj_rem_000daf1c_ptr, value->f_148);
        }
        GT_LOAD_FN(GenVfn_000daf1c_1, GT_LOAD_P(GenVt_000daf1c_ptr, entry->f_0)->f_28)(entry, offset);
        GT_LOAD_FN(GenVfn_000daf1c_1, GT_LOAD_P(GenVt_000daf1c_obj1, ((GenObj_rem_000daf1c_obj1 *) GT_LOAD_P(void, value->f_14c))->f_0)->f_c)(GT_LOAD_P(void, value->f_14c), offset);
        gen_callee_21f2e7_000e42ac(entry2);
        gen_callee_c7c5f8_000d5bbc(value, 0, 0);
        label_1:
        entry2->f_2d0 = 0;

        entry2->f_2d4 = 0;
        entry2->f_2b4_u8 = 1;
      }
    }
    else
    {
      if (entry2->f_2c8 == 3)
      {
        state = gen_callee_856ed2_000dade0(value, offset, state2 == 0);
      }
      else
      {
        state = gen_callee_b4589e_000da3f0(value, offset);
      }
      if (state != 0)
        goto label_1;
    }
    offset = offset + 1;
    offset2 = offset2 + 0x2f8;
  }
  while (1);
}
