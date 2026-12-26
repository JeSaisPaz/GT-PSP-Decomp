/* GT PSP EBOOT 0x003918e8 - leaf helper */
#include "gen_sg2_b6.h"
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

void gen_sg2_b6_003918e8(u32 value, GenObj_sg2_b6_arg1_c33e7e *value2, u32 value3, float fvalue4)
{
  GenFrame_003918e8 frame;
  s32 state;
  u8 *cursor;
  (void) value;
  if (value2 != 0)
  {
    if (GT_LOAD_P(void, value2->f_78_ptr) == 0)
    {
      cursor = (void *) GT_LOAD_P(void, value2->f_134_ptr);
    }
    else
    {
      GT_LOAD_FN(GenVfn_003918e8_1, GT_LOAD_P(GenVt_003918e8_obj1, ((GenObj_sg2_b6_003918e8_obj1 *) GT_LOAD_P(void, value2->f_78_ptr))->f_0)->f_2c)(((GenObj_sg2_b6_003918e8_obj1 *) GT_LOAD_P(void, value2->f_78_ptr)), value2, gt_ptr_from_u32(value3), fvalue4);
      value2->f_78 = 0;
      cursor = (void *) GT_LOAD_P(void, value2->f_134_ptr);
    }
    if ((cursor + (-0xc)) == gen_arru8_00571298)
    {
      cursor = (void *) GT_LOAD_P(void, value2->f_130_ptr);
    }
    else
    {
      state = gen_callee_fd4175_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        gen_callee_42d816_0038f554(cursor + (-0xc), frame.f_1f);
        cursor = (void *) GT_LOAD_P(void, value2->f_130_ptr);
      }
      else
      {
        cursor = (void *) GT_LOAD_P(void, value2->f_130_ptr);
      }
    }
    if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = gen_callee_fd4175_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_42d816_0038f554(cursor + (-0xc), &frame.f_20);
    }
    GT_STORE_P(value2->f_90 , gen_tbl_004d31e8);
    gen_callee_3f8dcc_002f084c(&value2->f_90_ptr1);
    gen_callee_f1265d_0006bca4(((void *) value2) + 0x64, 0, 0, 0.0f);
    gen_callee_f93589_0006f3f4(value2, 0, 0, 0.0f);
    gen_callee_b738e8_00360654(value2);
  }
  return;
}
