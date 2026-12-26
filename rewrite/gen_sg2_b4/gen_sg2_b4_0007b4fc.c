/* GT PSP EBOOT 0x0007b4fc - leaf helper */
#include "gen_sg2_b4.h"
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

void gen_sg2_b4_0007b4fc(GenObj_sg2_b4_arg0_00dbe6 *object, void *object2, u32 value3)
{
  void *handle;
  GenObj_sg2_b4_0007b4fc_ptr *entry;
  s32 state;
  entry = (void *) (&object->f_74);
  gen_callee_eb5189_00066d04(object, object2, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004bd130);
  GT_STORE_P(object->f_70 , gen_tbl_004bd16c);
  handle = gen_callee_0c0786_0035e344(0x54);
  gen_callee_7962c0_00080420(handle);
  gen_callee_f73e7a_0006bc04((void *) (((u8 *) handle) + 0x14));
  gen_callee_32bf07_0006d0dc((void *) (((u8 *) handle) + 0x28));
  gen_callee_bb6150_00080ac8((void *) (((u8 *) handle) + 0x3c));
  GT_STORE_P(object->f_74_ptr1 , handle);
  if ((gen_u8_00571df8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571df8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e00 , gen_tbl_004bd198);
    gen_callee_a3228d_00360494(gen_arru8_00571df8);
  }
  GT_STORE_P(object->f_78 , gen_arru8_00571e00);
  gen_callee_3239f2_00066aa4(object, (void *) (((u8 *) GT_LOAD_P(s32, entry->f_0)) + 0x3c));
  gen_callee_3239f2_00066aa4(object, GT_LOAD_P(s32, entry->f_0));
  gen_callee_3239f2_00066aa4(object, (void *) (((u8 *) GT_LOAD_P(s32, entry->f_0)) + 0x28));
  return;
}
