/* GT PSP EBOOT 0x003c0fb8 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_de335a *gen_38_e_003c0fb8(GenObj_38_e_arg0_de335a *object)
{
  GenObj_38_e_003c0fb8_ptr *entry;
  entry = gen_callee_0035e344(8);
  entry->f_0 = 0;
  entry->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c0f64(object, entry, 0);
  object->f_8 = 1;
  return object;
}
