/* GT PSP EBOOT 0x0039f88c - leaf helper */
#include "gen_bulk2_38_b_nt.h"

GenObj_38_b_nt_arg0_de335a *gen_38_b_nt_0039f88c(GenObj_38_b_nt_arg0_de335a *object)
{
  GenObj_38_b_nt_0039f88c_tmp *entry;
  u32 word;
  word = 0x447a0000;
  entry = gen_callee_0035e344(0x3f0);
  gen_callee_0039c210(entry);
  gen_callee_0039c140(entry);
  gen_callee_0039dc34(entry);
  gen_callee_0039e360(&entry->f_4);
  entry->f_4 = 0x3f800000;
  gen_callee_0039e2d4(&entry->f_8);
  entry->f_8 = 0x3f666666;
  gen_callee_0039e1e4(&entry->f_c);
  entry->f_c = word;
  gen_callee_0039e0f4(&entry->f_10);
  entry->f_10 = 0x3f800000;
  gen_callee_0039e004(&entry->f_14);
  entry->f_14 = 0;
  gen_callee_0039df14(&entry->f_18);
  entry->f_18 = 0x43480000;
  gen_callee_0039de24(((void *) entry) + 0x1c);
  entry->f_1c = 0;
  gen_callee_0039dba8(((void *) entry) + 4);
  gen_callee_0039d704(((void *) entry) + 0x20);
  gen_callee_0039d678(((void *) entry) + 0x30);
  entry->f_30 = 0x42c80000;
  gen_callee_0039d588(((void *) entry) + 0x34);
  entry->f_34 = word;
  gen_callee_0039d498(((void *) entry) + 0x38);
  entry->f_38 = 0;
  gen_callee_0039dab8(((void *) entry) + 0x20);
  gen_callee_0039f718(((void *) entry) + 0x3c);
  gen_callee_0039be44(((void *) entry) + 0x3dc);
  gen_callee_0039d964(((void *) entry) + 0x3dc);
  entry->f_3ec = 0;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  gen_callee_0039a2d4(object, entry, 0);
  object->f_8 = 1;
  return object;
}
