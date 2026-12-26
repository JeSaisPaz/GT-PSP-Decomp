/* GT PSP EBOOT 0x003c1ce0 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_de335a *gen_38_e_003c1ce0(GenObj_38_e_arg0_de335a *object)
{
  GenObj_38_e_003c1ce0_ptr *entry;
  entry = gen_callee_0035e344(0x18);
  gen_callee_003c1b70(entry);
  gen_callee_003c1c54(&entry->f_10);
  entry->f_10 = 0x3f800000;
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_c = 0x3f800000;
  entry->f_14 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c1a08(object, entry, 0);
  object->f_8 = 1;
  return object;
}
