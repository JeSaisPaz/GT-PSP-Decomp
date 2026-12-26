/* GT PSP EBOOT 0x003c7df4 - leaf helper */
#include "gen_bulk2_38_f.h"

GenObj_38_f_arg0_de335a *gen_38_f_003c7df4(GenObj_38_f_arg0_de335a *object)
{
  GenObj_38_f_003c7df4_ptr *entry;
  entry = gen_callee_0035e344(0x2c);
  gen_callee_003c7d68(entry);
  gen_callee_003c7cdc(&entry->f_4);
  gen_callee_003c7bec(&entry->f_8);
  gen_callee_003c7afc(&entry->f_c);
  gen_callee_003c7a0c(&entry->f_10);
  gen_callee_003c791c(&entry->f_14);
  gen_callee_003c782c(&entry->f_18);
  gen_callee_003c773c(((void *) entry) + 28);
  gen_callee_003c764c(((void *) entry) + 32);
  gen_callee_003c755c(((void *) entry) + 36);
  entry->f_0 = 0x3f800000;
  entry->f_20 = 0x3f000000;
  entry->f_24 = 0x3dcccccd;
  entry->f_4 = 0x3f000000;
  entry->f_8 = 0x3f000000;
  entry->f_c = 0x3dcccccd;
  entry->f_10 = 0x3f000000;
  entry->f_14 = 0x3dcccccd;
  entry->f_18 = 0x3f000000;
  entry->f_1c = 0x3dcccccd;
  entry->f_28 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003c1e74(object, entry, 0);
  object->f_8 = 1;
  return object;
}
