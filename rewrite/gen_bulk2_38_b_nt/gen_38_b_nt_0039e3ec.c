/* GT PSP EBOOT 0x0039e3ec - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_de335a *gen_38_b_nt_0039e3ec(GenObj_38_b_nt_arg0_de335a *object)
{
  GenObj_38_b_nt_0039e3ec_ptr *entry;
  entry = gen_callee_0035e344(0x20);
  gen_callee_0039e360(entry);
  entry->f_0 = 0x3f800000;
  gen_callee_0039e2d4(&entry->f_4);
  entry->f_4 = 0x3f666666;
  gen_callee_0039e1e4(&entry->f_8);
  entry->f_8 = 0x447a0000;
  gen_callee_0039e0f4(&entry->f_c);
  entry->f_c = 0x3f800000;
  gen_callee_0039e004(&entry->f_10);
  entry->f_10 = 0;
  gen_callee_0039df14(&entry->f_14);
  entry->f_14 = 0x43480000;
  gen_callee_0039de24(&entry->f_18);
  entry->f_18 = 0;
  entry->f_1c = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_00399c50(object, entry, 0);
  object->f_8 = 1;
  return object;
}
