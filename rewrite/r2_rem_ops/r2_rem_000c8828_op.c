/* GT PSP EBOOT 0x000c8828 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c8828_op(GenObj_rem_arg0_9d3597 *value, GenObj_rem_arg1_03ffee *value2, GenObj_rem_arg2_ce17bd *object3, GenObj_rem_arg3_718d10 *object4)
{
  u8 result;
  u32 result2;
  s32 state;
  GenObj_rem_000c8828_tmp3 *entry;
  u32 result3;
  s32 offset;
  offset = 0;
  value->f_10 = value2->f_1c;
  do
  {
    result = GT_LOAD_FN(GenVfn_000c8828_1, GT_LOAD_P(GenVt_000c8828_object3, object3->f_0)->f_44)(object3);
    result = result ^ 1;
    result2 = GT_LOAD_FN(GenVfn_000c8828_2, GT_LOAD_P(GenVt_000c8828_object4, object4->f_0)->f_5c)(object4);
    if ((result2 & 0x400) == 0)
    {
      result = 0;
    }
    result2 = GT_LOAD_FN(GenVfn_000c8828_2, GT_LOAD_P(GenVt_000c8828_object4, object4->f_0)->f_5c)(object4);
    if ((result2 & 0x1000) != 0)
    {
      result = 0;
    }
    state = GT_LOAD_FN(GenVfn_000c8828_3, GT_LOAD_P(GenVt_000c8828_object4, object4->f_0)->f_64)(object4);
    entry = gen_callee_000c7360(offset);
    offset = offset + 1;
    if (state != entry->f_2c)
    {
      result = 0;
    }
    entry->f_28 = result;
  }
  while (offset != 4);
  if (gen_u8_004e5b90 == '\0')
  {
    offset = gen_callee_0036041c(gen_arrs8_004e5b90);
    if (offset == 0)
    {
      result3 = value2->f_4;
      goto label_1;
    }
    GT_STORE_P(gen_ptr_004e5bb8 , gen_tbl_004bf508);
    gen_callee_00360494(gen_arru8_004e5b90);
    gen_callee_00373b1c(gen_code_000c8970);
  }
  result3 = value2->f_4;
  label_1:
  gen_callee_002eddc8(result3, gen_arru8_004e5bb8, 1);

  return;
}
