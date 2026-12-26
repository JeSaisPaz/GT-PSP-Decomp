/* GT PSP EBOOT 0x00053fc4 - leaf helper */
#include "gen_sg2_b2.h"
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

void gen_sg2_b2_00053fc4(GenObj_sg2_b2_arg0_03ef35 *value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  void *handle;
  handle = gen_callee_0c0786_0035e344(8);
  gen_callee_a8e5dd_000a39ac(handle, value2);
  if (handle != ((void *) GT_LOAD_P(void, value->f_14_ptr1)))
  {
    if (GT_LOAD_P(void, value->f_18_ptr2) == 0)
    {
      GT_STORE_P(value->f_14_ptr2 , (void *) handle);
    }
    else
    {
      GT_LOAD_FN(GenVfn_00053fc4_1, GT_LOAD_P(GenVt_00053fc4_obj1, ((GenObj_sg2_b2_00053fc4_obj1 *) GT_LOAD_P(void, value->f_18_ptr2))->f_0)->f_0)(((GenObj_sg2_b2_00053fc4_obj1 *) GT_LOAD_P(void, value->f_18_ptr2)), GT_LOAD_P(void, value->f_14_ptr1));
      value->f_18 = 0;
      value->f_14 = 0;
      GT_STORE_P(value->f_14_ptr2 , (void *) handle);
    }
    if ((gen_u8_005711e0 == '\0') && ((handle = gen_callee_156196_0036041c(gen_arrs8_005711e0), handle != 0)))
    {
      GT_STORE_P(gen_ptr_005711e8 , gen_tbl_004bb2d8);
      gen_callee_a3228d_00360494(gen_arru8_005711e0);
    }
    GT_STORE_P(value->f_18_ptr3 , (void *) gen_arru8_005711e8);
  }
  return;
}
