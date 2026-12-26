/* GT PSP EBOOT 0x0006f47c - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b3_0006f47c(GenObj_sg2_b3_arg0_5db428 *object)
{
  GenObj_sg2_b3_0006f47c_ptr *entry;
  s32 state;
  u32 *handle;
  handle = (void *) (&object->f_c_ptr1);
  gen_callee_4f33f2_0007a1e0(object);
  gen_callee_0f91ab_002f064c(handle);
  GT_STORE_P(object->f_0 , gen_tbl_004bba00);
  GT_STORE_P(object->f_c , gen_tbl_004bba2c);
  entry = gen_callee_0c0786_0035e344(0x170);
  entry->f_0 = 0;
  entry->f_4 = 0;
  gen_callee_4ff73b_001072f4(((void *) entry) + 8);
  entry->f_14 = 0x40400000;
  entry->f_10 = 0;
  entry->f_24 = 0;
  entry->f_2c = 0x3f800000;
  entry->f_30 = 0;
  entry->f_44 = entry->f_44 & 0xfffffff8;
  entry->f_34 = entry->f_2c;
  entry->f_38 = entry->f_30;
  entry->f_28 = 0x3f800000;
  entry->f_3c = entry->f_2c;
  entry->f_40 = entry->f_30;
  GT_STORE_P(entry->f_10c , gen_arru8_005712a4);
  entry->f_100 = entry->f_100 & 0xfffffff0;
  GT_STORE_P(entry->f_104 , gen_arru8_005712a4);
  GT_STORE_P(entry->f_108 , gen_arru8_005712a4);
  entry->f_74 = 0;
  entry->f_18 = 0;
  entry->f_20 = 0;
  entry->f_1c = 0;
  entry->f_44 = entry->f_44 | 4;
  GT_STORE_P(object->f_5c_ptr3 , (void *) entry);
  if ((gen_u8_00571398 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571398), state != 0)))
  {
    GT_STORE_P(gen_ptr_005713ac , gen_tbl_004bba60);
    gen_callee_a3228d_00360494(gen_arru8_00571398);
  }
  GT_STORE_P(object->f_60 , gen_arru8_005713ac);
  gen_callee_c9d2cb_002f0468(1.0f, handle);
  gen_callee_1d73d0_002f0470(200.0f, handle);
  gen_callee_7c17a7_002f0460(1.7647058963775635f, handle);
  gen_callee_86021c_0006e548(object->f_5c_u32, handle);
  return;
}
