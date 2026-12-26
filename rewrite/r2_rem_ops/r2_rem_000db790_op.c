/* GT PSP EBOOT 0x000db790 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000db790_op(GenObj_rem_arg0_89ce6c *value)
{
  u32 result;
  GenObj_rem_000db790_tmp2 *entry;
  GenObj_rem_000db790_tmp3 *entry2;
  s32 offset;
  s32 offset2;
  s32 offset3;
  u64 result2;
  s32 state;
  u32 e2_off;
  value->f_5bd = 0;
  value->f_c4 = 0;
  value->f_5be = 0;
  value->f_5bf = 0;
  value->f_5c4 = 0;
  result = gen_callee_3d38e9_000d1df8(((void *) value) + 4);
  value->f_59c = result;
  value->f_a8 = 0;
  offset2 = 0;
  value->f_ac = 0;
  value->f_a4 = 0;
  e2_off = 0;
  value->f_a0 = 0x1e;
  value->f_27 = 1;
  value->f_5a0 = 0;
  value->f_5c0 = 0;
  value->f_5a4 = 0;
  value->f_5a8 = 0;
  value->f_5ac = 0;
  value->f_1c = 0;
  value->f_1d = 0;
  value->f_22 = 0;
  value->f_23 = 0;
  value->f_98 = 0;
  value->f_5c1 = 0;
  value->f_5ba = 0;
  value->f_144 = 0;
  value->f_1f = 0;
  value->f_5b9 = 0;
  value->f_5b6 = 0;
  value->f_5bb = 0;
  value->f_5b0 = 0;
  value->f_24 = 1;
  value->f_25 = 1;
  value->f_28 = 0;
  do
  {
    *((u32 *) (((void *) (((void *) GT_LOAD_P(void, value->f_77c_ptr)) + offset2)) + 0x20)) = 0xffffffff;
    offset2 = offset2 + 0x38;
    *((u32 *) (void *) (((u8 *) GT_LOAD_P(void, value->f_780_ptr)) + e2_off)) = 0xffffffff;
    e2_off = e2_off + 8U;
  }
  while (offset2 != 0xe0);
  gen_callee_454700_000d81b8(value, 3);
  value->f_38 = 0;
  offset2 = 0;
  value->f_3c = 0;
  offset3 = 0;
  value->f_44 = 0;
  value->f_45 = 0;
  value->f_50 = 0;
  gen_callee_645adf_000cdf30(value->f_618);
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
  entry2->f_2c = 0;
  entry2->f_28 = 0;
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
  entry2->f_3c = 0;
  entry2->f_38 = 0;
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
  entry2->f_44 = 0;
  entry2->f_40 = 0;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_8 = 1;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_a = 5;
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
  entry2->f_48 = 0;
  entry2->f_4c = 0;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_14 = 0;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_f_u8 = 0;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_18_u8 = 0;
  GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)->f_19_u8 = 0;
  entry2 = (void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
  result2 = gen_callee_7b34bd_000d1e80(((void *) value) + 4);
  entry2->f_20 = result2;
  value->f_624 = 0;
  gen_callee_af3c56_000da24c(value, 1, 0);
  entry2 = (void *) value;
  while (1)
  {
    state = gen_callee_7de2b6_000d5f80(value);
    if (state <= offset2)
      break;
    entry = ((void *) GT_LOAD_P(void, value->f_c0_ptr)) + offset3;
    gen_callee_a959b8_000e4184(entry);
    entry->f_2d0 = 0;
    offset3 = offset3 + 0x2f8;
    entry->f_2d4 = 0;
    entry->f_2b4 = 1;
    gen_callee_2fab63_000e4cc0(entry);
    entry = GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130);
    entry2->f_58 = 0;
    offset = offset2 * 4;
    entry2->f_5c = 0;
    *((u8 *) (((void *) (((void *) entry) + offset2)) + 0x50)) = 0xff;
    *((s8 *) (((void *) (((void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)) + offset2)) + 0x54)) = (s8) offset2;
    *((u8 *) (((void *) (((void *) GT_LOAD_P(GenObj_rem_000db790_tmp2, value->f_130)) + offset2)) + 0x58)) = 0;
    offset2 = offset2 + 1;
    *((u32 *) (((void *) GT_LOAD_P(void, value->f_12c_ptr)) + offset)) = 0xffffffff;
    entry2 = ((void *) entry2) + 8;
  }

  if (value->f_14c != 0)
  {
    gen_callee_8a8343_fix041744_000f49ac(value->f_14c);
  }
  gen_callee_c7c5f8_000d5bbc(value, 0, 0);
  value->f_638 = 0;
  gen_callee_65709b_00332018(GT_LOAD_P(void, value->f_644_ptr), 0, 0x340);
  return;
}
