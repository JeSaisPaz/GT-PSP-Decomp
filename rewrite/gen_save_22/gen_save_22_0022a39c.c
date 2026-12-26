/* GT PSP EBOOT 0x0022a39c - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022a39c(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_c94104 *object4)
{
  u32 result;
  GenObj_save_22_0022a39c_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 != 1)
  {
    return gen_callee_b2edaa_0030679c(GT_LOAD_P(void, gen_ptr_004f2648), 0);
  }
  entry = GT_LOAD_P(GenObj_save_22_0022a39c_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result = GT_LOAD_FN(GenVfn_0022a39c_1, GT_LOAD_P(GenVt_0022a39c_ptr, entry->f_0)->f_3c)(entry);
  return gen_callee_b2edaa_0030679c(GT_LOAD_P(void, gen_ptr_004f2648), result);
}
