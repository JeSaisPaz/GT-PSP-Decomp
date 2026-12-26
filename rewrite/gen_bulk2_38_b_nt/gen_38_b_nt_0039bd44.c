/* GT PSP EBOOT 0x0039bd44 - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_de335a *gen_38_b_nt_0039bd44(GenObj_38_b_nt_arg0_de335a *object)
{
  GenObj_38_b_nt_0039bd44_ptr *entry;
  entry = gen_callee_0035e344(0x14);
  gen_callee_0039bc30(entry);
  entry->f_8 = 0;
  entry->f_4 = 0;
  entry->f_0 = 0;
  gen_callee_0039bb40(entry);
  gen_callee_0039b960(&entry->f_c);
  entry->f_c = 1;
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_10 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_0039915c(object, entry, 0);
  object->f_8 = 1;
  return object;
}
