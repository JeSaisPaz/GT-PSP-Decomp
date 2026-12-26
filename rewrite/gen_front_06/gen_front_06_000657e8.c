/* GT PSP EBOOT 0x000657e8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000657e8(GenObj_front_06_arg0_e2ebbd *value)
{
  GenFrame_000657e8 frame;
  GenObj_front_06_000657e8_ptr *entry;
  GenObj_front_06_000657e8_ptr2 *entry2;
  s32 offset;
  gen_callee_ca4485_00065d70(((void *) value) + 0x1b0);
  gen_callee_b53487_000771ec(((void *) value) + 0x74);
  gen_callee_b29add_000662ec(((void *) value) + 0x1b0, 0, 0, 0.0f);
  GT_STORE_P(value->f_1a0 , gen_tbl_004d30f8);
  gen_callee_699539_0038a4d0(value->f_1a4_u32, value->f_1a8, frame.f_20);
  if (value->f_1a4 != 0)
  {
    gen_callee_9c76c8_00331254(*((u32 *) (((void *) value) + 0x1a4)));
  }
  GT_STORE_P(value->f_1a0 , gen_tbl_004d3118);
  gen_callee_327878_0010762c(((void *) value) + 0x90);
  entry = (void *) GT_LOAD_P(void, value->f_84_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000657e8_1, GT_LOAD_P(GenVt_000657e8_ptr, entry->f_0)->f_0)(entry, value->f_80);
    value->f_84 = 0;
    value->f_80 = 0;
  }
  gen_callee_200263_00076d7c(((void *) value) + 0x74, 0, 0, 0.0f);
  gen_callee_da16fc_00324be0(((void *) value) + 0x48);
  gen_callee_26933a_0038f55c(((void *) value) + 0x30, value->f_38);
  entry2 = GT_LOAD_P(GenObj_front_06_000657e8_ptr2, value->f_2c);
  if ((entry2 != 0) && ((offset = entry2->f_8, entry2->f_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000657e8_2, GT_LOAD_P(GenVt_000657e8_ptr2, entry2->f_0)->f_c)(entry2);
  }
  gen_callee_ad8094_00324dc4(value);
  return;
}
