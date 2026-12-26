/* GT PSP EBOOT 0x003c22ec - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_de335a *gen_38_e_003c22ec(GenObj_38_e_arg0_de335a *object)
{
  GenObj_38_e_003c22ec_ptr *entry;
  entry = gen_callee_0035e344(0x14);
  gen_callee_003c224c(entry);
  entry->f_8 = 0x3f800000;
  entry->f_c = 0x3f000000;
  entry->f_0 = 0x3f800000;
  entry->f_4 = 0x3f800000;
  entry->f_10 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c20e4(object, entry, 0);
  object->f_8 = 1;
  return object;
}
