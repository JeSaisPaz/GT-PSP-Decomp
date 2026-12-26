/* GT PSP EBOOT 0x003c0e30 - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_de335a *gen_38_e_003c0e30(GenObj_38_e_arg0_de335a *object)
{
  GenObj_38_e_003c0e30_ptr *entry;
  entry = gen_callee_0035e344(8);
  GT_STORE_P(entry->f_0 , gen_arru8_005712a4);
  entry->f_4 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c0ddc(object, entry, 0);
  object->f_8 = 1;
  return object;
}
