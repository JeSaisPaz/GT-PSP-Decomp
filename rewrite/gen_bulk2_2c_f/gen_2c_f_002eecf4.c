/* GT PSP EBOOT 0x002eecf4 - leaf helper */
#include "gen_bulk2_2c_f.h"

void *gen_2c_f_002eecf4(GenObj_2c_f_arg0_9eba0d *object, void *value2)
{
  GenObj_2c_f_002eecf4_ptr *entry;
  GT_STORE_P(object->f_0 , value2);
  entry = gen_callee_002ee96c(value2);
  return gen_callee_003cf210(entry, GT_LOAD_P(void, entry->f_0), GT_LOAD_P(void, entry->f_4));
}
