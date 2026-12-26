/* GT PSP EBOOT 0x00084694 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_a2e909 *gen_front_08_00084694(GenObj_front_08_arg0_a2e909 *object, u32 value2, u32 value3)
{
  GenObj_front_08_arg0_a2e909 *entry;
  GenObj_front_08_00084694_tmp *entry2;
  entry = gen_callee_904ee9_000844c4(value2, value3);
  object->f_0 = entry->f_0;
  entry2 = GT_LOAD_P(GenObj_front_08_00084694_tmp, entry->f_4);
  GT_STORE_P(object->f_4_ptr1 , entry2);
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  return object;
}
