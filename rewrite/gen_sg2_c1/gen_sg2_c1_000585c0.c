/* GT PSP EBOOT 0x000585c0 - leaf helper */
#include "gen_sg2_c1.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c1_000585c0(GenObj_sg2_c1_arg0_07fba3 *object)
{
  GenObj_sg2_c1_000585c0_tmp *entry;
  GenObj_sg2_c1_000585c0_tmp2 *entry2;
  void *handle;
  s32 offset;
  s32 *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  void *handle8;
  offset = 4;
  object->f_4 = 0;
  gen_callee_43eac0_00324dcc(((void *) object) + 8);
  handle8 = gen_callee_0c0786_0035e344(0x138);
  GT_STORE_P(object->f_0_ptr1 , handle8);
  gen_callee_e5cf48_00332018(handle8, 0, 0x138);
  handle2 = (void *) GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  entry2 = gen_callee_7e7948_0036061c(0x628);
  entry2->f_4 = 4;
  entry = ((void *) entry2) + 8;
  do
  {
    offset = offset + (-1);
    gen_callee_cd0c7e_00059720(entry);
    entry = ((void *) entry) + 0x188;
  }
  while (offset != 0);
  *handle2 = (s32)(__INTPTR_TYPE__) (((void *) entry2) + 8);
  GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0)->f_78 = 0;
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  handle = gen_callee_bdb3e6_0030579c();
  handle3 = gen_callee_9adaf2_0030580c(handle);
  GT_STORE_P(entry->f_8c_ptr1 , handle3);
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  handle4 = gen_callee_0c0786_0035e344(8);
  gen_callee_aa63d2_000d25dc(handle4);
  GT_STORE_P(entry->f_7c_ptr1 , handle4);
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  handle5 = gen_callee_0c0786_0035e344(8);
  gen_callee_5ee8ca_00090444(handle5);
  GT_STORE_P(entry->f_80_ptr1 , handle5);
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  handle6 = gen_callee_0c0786_0035e344(8);
  gen_callee_216ac6_0008ff7c(handle6);
  GT_STORE_P(entry->f_84_ptr1 , handle6);
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  handle7 = gen_callee_0c0786_0035e344(0x88);
  gen_callee_c4b820_000d041c(handle7);
  GT_STORE_P(entry->f_88_ptr1 , handle7);
  entry = GT_LOAD_P(GenObj_sg2_c1_000585c0_tmp, object->f_0);
  entry->f_28 = 0xffffffff;
  entry->f_2c = 0;
  gen_callee_7140f7_000583c8(object);
  return;
}
