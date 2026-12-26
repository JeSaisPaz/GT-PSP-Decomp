/* GT PSP EBOOT 0x003c15dc - leaf helper */
#include "gen_bulk2_38_e.h"

GenObj_38_e_arg0_de335a *gen_38_e_003c15dc(GenObj_38_e_arg0_de335a *object)
{
  GenObj_38_e_003c15dc_ptr *entry;
  entry = gen_callee_0035e344(0x14);
  gen_callee_003c12e0(entry);
  entry->f_0 = 0x42c80000;
  gen_callee_003c13b0(&entry->f_4);
  entry->f_4 = 0x447a0000;
  gen_callee_003c1480(&entry->f_8);
  entry->f_8 = 0;
  gen_callee_003c1550(&entry->f_c);
  entry->f_c = 0;
  entry->f_10 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c1178(object, entry, 0);
  object->f_8 = 1;
  return object;
}
