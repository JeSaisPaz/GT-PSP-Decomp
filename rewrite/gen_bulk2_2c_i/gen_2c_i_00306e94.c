/* GT PSP EBOOT 0x00306e94 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00306e94(GenObj_2c_i_arg0_ec31b8 *object)
{
  GenObj_2c_i_00306e94_ptr *entry;
  s32 state;
  entry = gen_callee2_0035e344(0x2a450);
  entry->f_0 = 0;
  entry->f_b4 = 0;
  entry->f_b8 = 0;
  entry->f_bc = 0;
  entry->f_c0 = 0;
  gen_callee2_00305f98(((void *) entry) + 0xd4);
  gen_callee_00304b1c(((void *) entry) + 0x100);
  entry->f_104 = 0;
  entry->f_108 = 0;
  entry->f_10c = 0;
  entry->f_114 = 0;
  entry->f_118 = 0;
  entry->f_11c = 0;
  entry->f_11d = 0;
  gen_callee_0032b31c(((void *) entry) + 0x120);
  gen_callee2_003411a0(((void *) entry) + 0x9770);
  entry->f_4 = 0;
  entry->f_e = 0;
  entry->f_17 = 0;
  entry->f_f = 0;
  entry->f_10 = 0;
  entry->f_11 = 0;
  entry->f_12 = 0;
  entry->f_13 = 0;
  entry->f_14 = 0;
  entry->f_15 = 0;
  entry->f_16 = 0;
  entry->f_d = 0;
  entry->f_5 = 0;
  entry->f_6 = 0;
  entry->f_7 = 0;
  entry->f_8 = 0;
  entry->f_9 = 0;
  entry->f_a = 0;
  entry->f_b = 0;
  entry->f_c = 0;
  gen_callee_00332018(((void *) entry) + 0x18, 0, 0x18);
  gen_callee_00332018(((void *) entry) + 0x30, 0, 0x80);
  entry->f_cc = 0x1e;
  entry->f_b0 = 0;
  entry->f_c8 = 0x3c;
  entry->f_d0 = 0x5a;
  GT_STORE_P(entry->f_110 , ((void *) entry) + 0x9770);
  entry->f_b2 = 0;
  entry->f_b1 = 0;
  entry->f_c4 = 0x3c;
  GT_STORE_P(object->f_0 , entry);
  if ((gen_u8_00573340 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00573340), state != 0)))
  {
    GT_STORE_P(gen_ptr_00573348 , gen_tbl_004d3b20);
    gen_callee_00360494(gen_arru8_00573340);
  }
  GT_STORE_P(object->f_4 , gen_arru8_00573348);
  if (GT_LOAD_P(void, gen_ptr_005433bc) == 0)
  {
    GT_STORE_P(gen_ptr_005433bc , object);
  }
  return;
}
