/* GT PSP EBOOT 0x0009d854 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009d854(float value_float, GenObj_front_08_arg1_77a2f1 *value2, s32 value3, GenObj_front_08_arg3_5f8e73 *object4)
{
  s32 state;
  u32 result;
  GenObj_front_08_0009d854_ptr *entry;
  entry = ((void *) GT_LOAD_P(GenObj_front_08_0009d854_ptr, value2->f_8)) + ((*((s16 *) (((void *) GT_LOAD_P(GenObj_front_08_0009d854_ptr, value2->f_10)) + (value3 * 2)))) * 0x430);
  state = GT_LOAD_FN(GenVfn_0009d854_1, GT_LOAD_P(GenVt_0009d854_ptr, entry->f_0)->f_7c)(entry, gt_ptr_from_u32(*((u32 *) (((void *) value2) + 0x8))), object4);
  if (state == 0)
  {
    return;
  }
  result = gen_callee_53b526_00148ff8(value2->f_54, value3);
  gen_callee_b0797f_0013d06c(*((float *) (((void *) object4) + 0x0)), *((float *) (((void *) object4) + 0x4)), *((float *) (((void *) object4) + 0x8)), value_float, result, value3, 0xffffffff, 0xffffffff, 1);
  GT_LOAD_FN(GenVfn_0009d854_2, GT_LOAD_P(GenVt_0009d854_ptr, entry->f_0)->f_30)(entry, 0);
  return;
}
