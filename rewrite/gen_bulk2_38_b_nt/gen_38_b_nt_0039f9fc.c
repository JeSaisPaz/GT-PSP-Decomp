/* GT PSP EBOOT 0x0039f9fc - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_de335a *gen_38_b_nt_0039f9fc(GenObj_38_b_nt_arg0_de335a *object)
{
  GenObj_38_b_nt_0039f9fc_tmp *entry;
  entry = gen_callee_0035e344(0x78);
  gen_callee_0039f678(entry);
  gen_callee_0039f5d8(((void *) entry) + 0x10);
  gen_callee_0039f4d4(((void *) entry) + 0x20);
  gen_callee_0039f3d0(((void *) entry) + 0x30);
  gen_callee_0039f2cc(((void *) entry) + 0x40);
  gen_callee_0039f1c8(((void *) entry) + 0x50);
  gen_callee_0039f0d8(((void *) entry) + 0x60);
  gen_callee_0039efe8(((void *) entry) + 100);
  gen_callee_0039eef8(((void *) entry) + 0x68);
  gen_callee_0039ee08(((void *) entry) + 0x6c);
  gen_callee_0039ed18(((void *) entry) + 0x70);
  entry->f_74 = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_003997e0(object, entry, 0);
  object->f_8 = 1;
  return object;
}
