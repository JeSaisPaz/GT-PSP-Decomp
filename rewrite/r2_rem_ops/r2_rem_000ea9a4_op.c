/* GT PSP EBOOT 0x000ea9a4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ea9a4_op(GenObj_rem_arg0_88b1b8 *object)
{
  void *handle;
  GenObj_rem_000ea9a4_ptr *entry;
  GenObj_rem_000ea9a4_ptr2 *entry2;
  s32 state;
  GenObj_rem_000ea9a4_ptr3 *entry3;
  s32 offset;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  offset = 4;
  GT_STORE_P(object->f_0 , gen_tbl_004bf970);
  object->f_a4 = 0;
  object->f_a8 = 0;
  handle = gen_callee_0c0786_0035e344(1);
  gen_callee_0c8ae1_000eb418(handle);
  GT_STORE_P(object->f_ac_ptr1 , handle);
  object->f_b0 = 0;
  object->f_b4 = 0;
  object->f_b8 = 0;
  object->f_bc = 0;
  object->f_c0 = 0;
  gen_callee_43eac0_00324dcc(((void *) object) + 0xc4);
  gen_callee_43eac0_00324dcc(((void *) object) + 0xec);
  handle2 = gen_callee_0c0786_0035e344(0x288);
  gen_callee_638096_000eb210(handle2);
  GT_STORE_P(object->f_114_ptr1 , handle2);
  handle3 = gen_callee_0c0786_0035e344(0x30);
  gen_callee_b0718c_000eaf20(handle3);
  GT_STORE_P(object->f_118_ptr1 , handle3);
  object->f_11c = 0;
  object->f_120 = 0;
  object->f_124 = 0;
  object->f_178 = 0xffff;
  object->f_130 = 0;
  object->f_134 = 0;
  object->f_12a = 0;
  object->f_12c = 0;
  object->f_180 = 0;
  object->f_184 = 0;
  object->f_128 = 0xffff;
  object->f_17a = 0;
  object->f_17c = 0;
  gen_callee_43eac0_00324dcc(((void *) object) + 0x1c8);
  object->f_208 = 0;
  object->f_20c = 0;
  object->f_1f0 = 0;
  object->f_1f4 = 0;
  object->f_1f8 = 0;
  object->f_1fc = 0;
  object->f_200 = 0;
  entry3 = ((void *) object) + 0x218;
  do
  {
    offset = offset + (-1);
    gen_callee_65709b_00332018(entry3, 0, 0x80);
    entry3->f_0 = 0xffff;
    entry3->f_88 = 0;
    entry3->f_89 = 0;
    entry3->f_80 = 0;
    entry3->f_84 = 0;
    entry3 = ((void *) entry3) + 0x90;
  }
  while (offset != 0);
  object->f_524 = 1;
  object->f_504 = 0;
  object->f_500 = 0;
  object->f_52f = 0xff;
  object->f_4e0 = 0;
  object->f_4e4 = 0;
  object->f_4ec = 0;
  object->f_4f4 = 0;
  object->f_4f8 = 0;
  object->f_510 = 0xffffffff;
  object->f_514 = 0;
  object->f_518 = 0;
  object->f_51c = 0;
  object->f_520 = 0;
  object->f_521 = 0;
  object->f_522 = 0;
  object->f_523 = 0;
  object->f_525 = 0;
  object->f_526 = 0;
  object->f_527 = 0;
  object->f_528 = 0;
  object->f_529 = 0;
  object->f_52a = 0;
  object->f_52b = 0;
  object->f_52c = 0;
  object->f_52d = 0xff;
  object->f_52e = 0xff;
  object->f_530 = 0;
  object->f_534 = 0;
  object->f_538 = 0;
  object->f_53c = 0;
  object->f_540 = 0;
  handle4 = gen_callee_7e7948_0036061c(0x400);
  GT_STORE_P(object->f_544_ptr1 , handle4);
  object->f_54c = 0xffffffff;
  object->f_548 = 0xffffffff;
  object->f_550 = 0;
  object->f_554 = 0;
  gen_callee_65709b_00332018(((void *) object) + 4, 0, 0xa0);
  gen_callee_e5cf48_00332018(((void *) object) + 536, 0, 0x240);
  handle5 = gen_callee_bdb3e6_0030579c();
  handle6 = gen_callee_9adaf2_0030580c(handle5);
  GT_STORE_P(object->f_a8_ptr2 , (void *) handle6);
  handle7 = gen_callee_7e7948_0036061c(8);
  GT_STORE_P(object->f_120_ptr2 , (void *) handle7);
  object->f_4e8 = 0;
  object->f_4f0 = 0;
  gen_callee_e34e6d_000e9494(((void *) object) + 1216);
  entry2 = ((void *) object) + 1112;
  entry = (void *) object;
  offset = 0;
  entry3 = (void *) object;
  do
  {
    entry3 = ((void *) entry3) + 40;
    state = offset + 1;
    entry->f_468 = 0;
    entry->f_46c = 0;
    entry->f_488 = 0;
    entry->f_48c = 0;
    entry = ((void *) entry) + 8;
    entry2->f_0 = 0;
    entry2 = ((GenObj_rem_000ea9a4_ptr2 *)(void *)(((u8 *)(entry2)) + (2)));
    *((u8 *) ((((u8 *) object) + offset) + 0x210)) = 0;
    *((u8 *) ((((u8 *) object) + offset) + 0x460)) = 0;
    *((u8 *) ((((u8 *) object) + offset) + 0x4b0)) = 0;
    *((u8 *) ((((u8 *) object) + offset) + 0x4b4)) = 0xff;
    *((u8 *) ((((u8 *) object) + offset) + 0x4ac)) = 0;
    *((u8 *) ((((u8 *) object) + offset) + 0x4b8)) = 0;
    entry3->f_0_u32 = 0;
    *((u8 *) ((((u8 *) object) + offset) + 0x4a8)) = 0xff;
    offset = state;
  }
  while (state != 4);
  return;
}
