/* GT PSP EBOOT 0x0022a0a8 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a0a8(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_b6d5d2 *object4)
{
  void *handle;
  u32 result;
  GenObj_save_22_0022a0a8_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 < 1)
  {
    return;
  }
  handle = gen_callee_9adaf2_0030580c(GT_LOAD_P(void, gen_ptr_004f2648));
  entry = GT_LOAD_P(GenObj_save_22_0022a0a8_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result = GT_LOAD_FN(GenVfn_0022a0a8_1, GT_LOAD_P(GenVt_0022a0a8_ptr, entry->f_0)->f_30)(entry);
  gen_callee_50a4dd_00305040(handle, result);
  return;
}
