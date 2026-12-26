/* GT PSP EBOOT 0x002ee758 - leaf helper */
#include "gen_bulk2_2c_f.h"

float gen_2c_f_002ee758(u32 *object, GenObj_2c_f_arg1_c76783 *object2)
{
  GenObj_2c_f_arg1_c76783 *entry;
  float fvalue;
  entry = gen_callee_002ee724(*object);
  fvalue = 0.0f;
  if (entry != 0)
  {
    fvalue = ((object2->f_0 * entry->f_0) + (object2->f_4 * entry->f_4)) + (object2->f_8 * entry->f_8);
  }
  return fvalue;
}
