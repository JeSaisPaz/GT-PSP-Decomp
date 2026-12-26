/* GT PSP EBOOT 0x0000bee4 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_0000bee4(GenObj_front_arg0_8c7a7b *object)
{
  GenObj_front_0000bee4_ptr *entry;
  s32 state;
  gen_callee_00167df8(object);
  GT_STORE_P(object->f_0 , gen_tbl_004b57a8);
  GT_STORE_P(object->f_38 , gen_tbl_004b59e0);
  entry = gen_callee_0035e344(0x2e0);
  entry->f_0 = 0;
  entry->f_4 = 0;
  entry->f_8 = 0;
  entry->f_9 = 0;
  entry->f_10 = 0;
  entry->f_238 = 0;
  entry->f_234 = 0;
  entry->f_230 = 0;
  entry->f_244 = 0;
  entry->f_240 = 0;
  entry->f_26c = 0xffffffff;
  entry->f_290 = 5999999;
  entry->f_2ca = 4;
  entry->f_2d4 = 0x3f800000;
  entry->f_23c = 0;
  entry->f_270 = 0;
  entry->f_274 = 0;
  entry->f_278 = 0;
  entry->f_294 = 0;
  entry->f_2c8 = 0;
  gen_callee_00272aa0(((void *) entry) + 0x2d8);
  GT_STORE_P(object->f_e8_ptr1 , entry);
  if ((gen_u8_00571108 == '\0') && ((state = gen_callee_0036041c(gen_arrs8_00571108), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571110 , gen_tbl_004b8fe8);
    gen_callee_00360494(gen_arru8_00571108);
  }
  GT_STORE_P(object->f_ec , gen_arru8_00571110);
  return;
}
