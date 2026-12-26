/* GT PSP EBOOT 0x0022e350 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022e350(GenObj_save_22_arg0_2c69bf *value, u32 value2, u32 value3)
{
  void *handle;
  s32 state;
  GenObj_save_22_0022e350_ptr *entry;
  handle = gen_callee_0c0786_0035e344(0xc24);
  gen_callee_ce2ff7_0034d5fc(handle, value2, value3);
  GT_STORE_P(value->f_42c_ptr1 , handle);
  gen_callee_1230f0_fixf3ee0f_0034d740(handle, ((void *) value) + 0x18, gen_code_0022ed14, gt_u32_from_ptr((const void *)gen_func_0022ef9c), gen_func_0022e618);
  state = gen_callee_1a9a2b_0034dd60(GT_LOAD_P(GenObj_save_22_0022e350_ptr, value->f_42c));
  entry = GT_LOAD_P(GenObj_save_22_0022e350_ptr, value->f_42c);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0022e350_1, GT_LOAD_P(GenVt_0022e350_ptr, entry->f_0)->f_4)(entry);
  }
  GT_STORE_P(value->f_42c , 0);
  return (u8) (state == 0);
}
