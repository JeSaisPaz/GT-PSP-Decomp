/* GT PSP EBOOT 0x000d271c - leaf helper */
#include "r2_rem_ops.h"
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

void r2_rem_000d271c_op(GenObj_rem_arg0_c58012 *object, GenObj_rem_arg1_35c339 *object2)
{
  u16 word;
  u16 word2;
  u16 word3;
  s32 offset;
  u32 word4;
  u32 word5;
  u32 word6;
  GenObj_rem_000d271c_ptr *entry;
  GenObj_rem_000d271c_ptr *entry2;
  GenObj_rem_000d271c_ptr3 *entry3;
  GenObj_rem_000d271c_ptr4 *entry4;
  u32 *handle;
  s32 state;
  offset = gen_callee_be4eff_0035e344(0x118);
  gen_callee_3254b3_000eb524(offset + 0x82);
  object->f_0 = offset;
  if ((gen_u8_00571fd8 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571fd8), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571fe0 , gen_tbl_004bf6f8);
    gen_callee_a3228d_00360494(gen_arru8_00571fd8);
  }
  entry = GT_LOAD_P(GenObj_rem_000d271c_ptr, object2->f_0);
  GT_STORE_P(object->f_4_ptr , gen_arru8_00571fe0);
  handle = ((void *) entry) + 0x60;
  entry2 = (void *) GT_LOAD_P(void, object->f_0_ptr);
  do
  {
    word4 = entry->f_4_u32;
    word5 = entry->f_8;
    word6 = entry->f_c;
    entry2->f_0_u32 = entry->f_0_u32;
    entry = ((void *) entry) + 0x10;
    entry2->f_4_u32 = word4;
    entry2->f_8 = word5;
    entry2->f_c = word6;
    entry2 = ((void *) entry2) + 0x10;
  }
  while (((void *) entry) != handle);
  entry = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000d271c_ptr, object2->f_0))) + (0x60)));
  entry2 = ((void *)(((u8 *)(GT_LOAD_P(void, object->f_0_ptr))) + (0x60)));
  handle = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000d271c_ptr, object2->f_0))) + (0x80)));
  if (((gt_ptr_misalign(entry, 4) | gt_ptr_misalign(entry2, 4))) == 0)
  {
    do
    {
      word4 = entry->f_4_u32;
      word5 = entry->f_8;
      word6 = entry->f_c;
      entry2->f_0_u32 = entry->f_0_u32;
      entry = ((void *) entry) + 0x10;
      entry3 = ((void *) entry2) + 0x10;
      entry2->f_4_u32 = word4;
      entry2->f_8 = word5;
      entry2->f_c = word6;
      entry2 = (void *) entry3;
    }
    while (((void *) entry) != handle);
    word3 = entry->f_0;
  }
  else
  {
    do
    {
      word3 = entry->f_2;
      word = entry->f_4;
      word2 = entry->f_6;
      entry2->f_0 = entry->f_0;
      entry = (void *) (&entry->f_8);
      entry3 = ((GenObj_rem_000d271c_ptr3 *)(void *)(((u8 *)(entry2)) + (8)));
      entry2->f_2 = word3;
      entry2->f_4 = word;
      entry2->f_6 = word2;
      entry2 = (void *) entry3;
    }
    while (((void *) entry) != handle);
    word3 = entry->f_0;
  }
  entry3->f_0 = word3;
  entry2 = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000d271c_ptr, object2->f_0))) + (0x82)));
  entry = ((void *)(((u8 *)(GT_LOAD_P(void, object->f_0_ptr))) + (0x82)));
  handle = ((void *)(((u8 *)(GT_LOAD_P(GenObj_rem_000d271c_ptr, object2->f_0))) + (0x112)));
  if (((gt_ptr_misalign(entry2, 4) | gt_ptr_misalign(entry, 4))) == 0)
  {
    do
    {
      word4 = entry2->f_4_u32;
      word5 = entry2->f_8;
      word6 = entry2->f_c;
      entry->f_0_u32 = entry2->f_0_u32;
      entry2 = ((GenObj_rem_000d271c_ptr *)(void *)(((u8 *)(entry2)) + (16)));
      entry3 = ((GenObj_rem_000d271c_ptr3 *)(void *)(((u8 *)(entry)) + (16)));
      entry->f_4_u32 = word4;
      entry->f_8 = word5;
      entry->f_c = word6;
      entry = (void *) entry3;
    }
    while (((void *) entry2) != handle);
    entry3->f_0_u32 = entry2->f_0_u32;
  }
  else
  {
    do
    {
      entry4 = (void *) entry;
      entry3 = (void *) entry2;
      word3 = entry3->f_2;
      word = entry3->f_4;
      word2 = entry3->f_6;
      entry4->f_0 = entry3->f_0;
      entry2 = ((GenObj_rem_000d271c_ptr *)(void *)(((u8 *)(entry3)) + (8)));
      entry4->f_2 = word3;
      entry4->f_4 = word;
      entry4->f_6 = word2;
      entry = ((GenObj_rem_000d271c_ptr *)(void *)(((u8 *)(entry4)) + (8)));
    }
    while (((void *) entry2) != handle);
    word3 = entry2->f_0;
    entry4->f_a = entry3->f_a;
    entry4->f_8 = word3;
  }
  return;
}
