/* GT PSP EBOOT 0x0009d7a8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009d7a8(GenObj_front_08_arg0_2a0948 *value, s32 value2, u32 value3, u32 value4, u32 value5)
{
  s32 state;
  GenObj_front_08_0009d7a8_ptr *entry;
  s32 state2;
  entry = ((void *) GT_LOAD_P(GenObj_front_08_0009d7a8_ptr, value->f_8)) + ((*((s16 *) (((void *) GT_LOAD_P(GenObj_front_08_0009d7a8_ptr, value->f_10)) + (value2 * 2)))) * 0x430);
  state = GT_LOAD_FN(GenVfn_0009d7a8_1, GT_LOAD_P(GenVt_0009d7a8_ptr, entry->f_0)->f_7c)(entry, gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x8))), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5);
  if ((state == 0) || ((state2 = gen_callee_7a0390_0009f844(entry), state2 == 0)))
  {
    return;
  }
  gen_callee_92f1be_000ab2f8(value->f_50, value2);
  gen_callee_a4ce40_0009f718(entry);
  return;
}
