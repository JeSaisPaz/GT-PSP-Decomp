/* GT PSP EBOOT 0x00083180 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_ca1584 *gen_front_08_00083180(GenObj_front_08_arg0_ca1584 *object, u32 value2, u32 value3)
{
  GenObj_front_08_arg0_ca1584 *entry;
  GenObj_front_08_00083180_tmp *entry2;
  entry = gen_callee_2da1bc_00083094(value2, value3);
  object->f_0 = entry->f_0;
  entry2 = GT_LOAD_P(GenObj_front_08_00083180_tmp, entry->f_4);
  GT_STORE_P(object->f_4_ptr1 , entry2);
  if (entry2 != 0)
  {
    entry2->f_4 = entry2->f_4 + 1;
  }
  return object;
}
