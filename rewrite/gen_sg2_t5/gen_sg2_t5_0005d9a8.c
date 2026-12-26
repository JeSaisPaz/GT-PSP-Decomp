/* GT PSP EBOOT 0x0005d9a8 - leaf helper */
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

s32 gen_sg2_t5_0005d9a8(GenObj_sg2_t5_arg0_964547 *object, void *value2, void *value3, void *value4, void *value5)
{
  GenFrame_0005d9a8 frame;
  void *handle;
  s32 state;
  GenObj_sg2_t5_0005d9a8_tmp3 *entry;
  void *handle2;
  s32 state2;
  gen_callee_e971d6_00090098(((void *) GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)) + 0x3f88, value3);
  gen_callee_970465_0008fc40(((void *) GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)) + 0x3f90, value4);
  gen_callee_c4b820_000d041c(frame.f_b0);
  if (value5 != 0)
  {
    gen_callee_108be1_000d04bc(frame.f_b0, value5);
  }
  handle = gen_callee_bdb3e6_0030579c();
  handle2 = gen_callee_9adaf2_0030580c(handle);
  state = gen_callee_26694d_00304a0c(handle2, 0);
  if (0 < state)
  {
    frame.f_34 = gen_callee_26694d_00304a0c(handle2, 0);
  }
  frame.f_30 = gen_callee_b649d7_00304a58(handle2);
  gen_callee_0e7768_0005d8e8(GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0), 0);
  if (value2 != 0)
  {
    gen_callee_0b3a83_000d0824(GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5ac + 4, value2);
  }
  state2 = gen_callee_92ece7_000dba68(GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5ac, frame.f_b0, 1);
  if (state2 != 0)
  {
    GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5a9_u8 = 1;
    GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005d9a8_3, GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5b8)->f_30 , object);
    GT_STORE_P(GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005d9a8_3, GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5b8)->f_2c_ptr1 , (void *) gen_func_0005cb3c);
    entry = (void *) GT_LOAD_P(GenObj_sg2_t5_GenObjNest_0005d9a8_3, GT_LOAD_P(GenObj_sg2_t5_0005d9a8_tmp3, object->f_0)->f_5b8);
    GT_STORE_P(entry->f_24_ptr2 , (void *) gen_func_0005b550);
    GT_STORE_P(entry->f_20_ptr2 , (void *) gen_func_0005dfd0);
    GT_STORE_P(*((GT_PTR32(u8) *) (((u8 *) entry) + 0x28)), gen_code_0005cc2c);
    gen_callee_39957b_0005a7dc(object);
  }
  gen_callee_ae51e0_000d035c(frame.f_b0);
  return state2;
}
