/* GT PSP EBOOT 0x0006b1b4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006b1b4(GenObj_front_06_arg0_b8730a *value)
{
  GenObj_front_06_0006b1b4_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006b1b4_tmp, value->f_70);
  if ((*((s32 *) (((void *) GT_LOAD_P(void, entry->f_130)) + (-0xc)))) != 0)
  {
    gen_callee_68d3e4_000679a4(value->f_1c, 0, *((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x70)))) + 0x130)));
    entry = GT_LOAD_P(GenObj_front_06_0006b1b4_tmp, value->f_70);
  }
  gen_callee_6f8aaa_0006b0e0(entry);
  return;
}
