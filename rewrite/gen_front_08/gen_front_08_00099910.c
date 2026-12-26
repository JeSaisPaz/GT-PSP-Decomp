/* GT PSP EBOOT 0x00099910 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00099910(GenObj_front_08_arg0_39fdc3 *object)
{
  GenObj_front_08_00099910_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_08_00099910_tmp, object->f_0);
  gen_callee_a875ed_003304e0(entry);
  entry->f_30 = 0;
  return gen_callee_bdf83c_0033057c(entry);
}
