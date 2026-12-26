/* GT PSP EBOOT 0x000a0a9c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_000a0a9c(GenVtObj_front_08_004beddc *object)
{
  GenFrame_000a0a9c frame;
  GenVtObj_front_08_004beddc *entry;
  s32 offset;
  GT_STORE_P(object->f_0 , gen_tbl_004be9a8);
  object->f_4 = 0;
  gen_callee_282950_000a39ac(((void *) object) + 8, 0);
  GT_STORE_P(object->f_10_ptr1 , gen_tbl_004beac8);
  GT_STORE_P(object->f_20 , gen_tbl_004becb8);
  object->f_14 = GenBitsF32((u32) 0x44af0000);
  entry = ((void *) object) + 0x5c;
  offset = 3;
  object->f_18 = 0;
  GT_STORE_P(object->f_24 , gen_tbl_004beddc);
  object->f_38 = 1;
  GT_STORE_P(object->f_28_ptr1 , object);
  object->f_30 = 0;
  object->f_3c = 0;
  object->f_50 = GenBitsF32((u32) 0x3f800000);
  object->f_54 = 0;
  object->f_58 = 0;
  object->f_59 = 0;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry->f_0_ptr1 , 0);
    entry->f_4 = 0x3f800000;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry = (void *) (&entry->f_18);
  }
  while (offset != (-1));
  object->f_c0 = 0x12345678;
  offset = 3;
  entry = ((void *) object) + 0xc4;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry->f_0 , gen_tbl_004bedf8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    GT_STORE_P(entry->f_c_ptr2 , (void *) gen_tbl_004bee78);
    entry->f_18 = 0;
    entry->f_10 = 0;
    entry->f_14_u32 = 0;
    entry = ((void *) entry) + 0x1c;
  }
  while (offset != (-1));
  entry = ((void *) object) + 0x134;
  offset = 3;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(entry->f_0 , gen_tbl_004bee48);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry = ((void *) entry) + 12;
  }
  while (offset != (-1));
  object->f_1c0 = 0;
  object->f_1c4 = 0;
  object->f_1c8 = 0;
  object->f_1cc = 0;
  object->f_1d0 = 0;
  object->f_1d4 = 0;
  object->f_1d8 = 0;
  object->f_1dc = 0;
  object->f_1de = 0;
  object->f_40 = 0;
  object->f_44 = 0;
  object->f_48 = 0;
  object->f_4c = 0;
  gen_callee_b517c3_000a6504(((void *) object) + 32, 0);
  object->f_269 = 1;
  object->f_1e0 = 0;
  object->f_1e4 = 0;
  object->f_268 = 0;
  object->f_26c = 0;
  gen_callee_71b545_000a7254(((void *) object) + 624);
  GT_STORE_P(object->f_318 , gen_tbl_004bec30);
  object->f_2f8 = 1;
  object->f_2fc = 0;
  object->f_310 = 0;
  GT_STORE_P(object->f_31c , gen_tbl_004bec4c);
  object->f_324 = 0xffff;
  object->f_320 = 0;
  object->f_328 = 0;
  object->f_334 = 0;
  object->f_330 = 0;
  object->f_32c = 0;
  object->f_338 = 0;
  object->f_340 = 0;
  object->f_33c = 0;
  object->f_344 = 0xffffffff;
  object->f_348 = 0;
  gen_callee_bfedd8_0015d058(((void *) object) + 1052, ((void *) object) + 844, ((void *) object) + 1036, 4);
  gen_callee_ca6122_0034a648(frame.f_50);
  gen_callee_c596d1_000a02bc(object, frame.f_50);
  object->f_2d8 = 0;
  object->f_2e4 = 0;
  object->f_2dc = 0;
  object->f_2e0 = 0;
  object->f_2e8 = 0;
  object->f_2f4 = 0;
  object->f_2ec = 0;
  object->f_2f0 = 0;
  return gen_callee_e5cf48_00332018(((void *) object) + 488, 0, 0x80);
}
