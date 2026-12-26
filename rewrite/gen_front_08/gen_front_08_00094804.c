/* GT PSP EBOOT 0x00094804 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00094804(GenObj_front_08_arg0_ce8a12 *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  (void) value4;
  GenObj_front_08_00094804_ptr *entry;
  (void) value2;
  gen_callee_e49c46_000f5190(value, value2, value3, value4, value5, value6);
  entry = GT_LOAD_P(GenObj_front_08_00094804_ptr, value->f_40);
  if (entry == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_00094804_1, GT_LOAD_P(GenVt_00094804_ptr, entry->f_0)->f_24)(entry, value3);
  return;
}
