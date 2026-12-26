/* GT PSP EBOOT 0x0005db20 - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

s32 gen_sg2_t5_0005db20(GenObj_sg2_t5_arg0_6b7232 *object, u32 value2, void *value3, void *value4, u32 value5)
{
  u32 result;
  GenObj_sg2_t5_0005db20_tmp2 *entry;
  s32 word;
  GenObj_sg2_t5_GenObjNest_0005db20_1 *handle;
  s32 state;
  gen_callee_e971d6_00090098(((void *) GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)) + 0x3f88, value3);
  gen_callee_970465_0008fc40(((void *) GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)) + 0x3f90, value4);
  handle = (void *) GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0);
  result = gen_callee_b5a63d_000d2310(value2);
  gen_callee_0e7768_0005d8e8(handle, result);
  state = gen_callee_2d4817_000dbb68(GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5ac, value2, value5, 0, 1);
  if (state != 0)
  {
    GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5a9_u8 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005db20_3, GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5b8)->f_30 , object);
    GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005db20_3, GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5b8)->f_2c_ptr1 , (void *) gen_func_0005cb3c);
    entry = (void *) GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005db20_3, GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5b8);
    GT_STORE_P(entry->f_24_ptr2 , (void *) gen_func_0005b550);
    GT_STORE_P(entry->f_20_ptr2 , (void *) gen_func_0005dfd0);
    GT_STORE_P(*((GT_PTR32(u8) *) (((void *) GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005db20_3, GT_LOAD_P(GenObj_sg2_t5_0005db20_tmp2, object->f_0)->f_5b8)) + 0x28)), gen_code_0005cc2c);
    gen_callee_39957b_0005a7dc(object);
  }
  return state;
}
