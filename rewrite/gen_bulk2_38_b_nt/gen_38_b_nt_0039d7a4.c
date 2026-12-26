/* GT PSP EBOOT 0x0039d7a4 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_de335a *gen_38_b_nt_0039d7a4(GenObj_38_b_nt_arg0_de335a *object)
{
  GenObj_38_b_nt_0039d7a4_tmp *entry;
  entry = gen_callee_0035e344(0x20);
  gen_callee_0039d704(entry);
  gen_callee_0039d678(&entry->f_10);
  entry->f_10 = 0x42c80000;
  gen_callee_0039d588(&entry->f_14);
  entry->f_14 = 0x447a0000;
  gen_callee_0039d498(&entry->f_18);
  entry->f_18 = 0;
  entry->f_1c = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_00399a24(object, entry, 0);
  object->f_8 = 1;
  return object;
}
