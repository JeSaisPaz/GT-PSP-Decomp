/* GT PSP EBOOT 0x000eba1c - leaf helper */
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

u64 r2_rem_000eba1c_op(GenObj_rem_arg0_8bdd00 *value, u32 value2, GenObj_rem_arg2_e6f827 *object3)
{
  GenFrame_000eba1c frame;
  u16 word;
  u16 word2;
  u8 word3;
  u16 word4;
  u32 word5;
  u32 word6;
  s32 offset;
  u32 word7;
  GenObj_rem_000eba1c_ptr *entry;
  GenObj_rem_arg2_e6f827 *entry2;
  GenObj_rem_arg2_e6f827 *entry3;
  s32 offset2;
  (void) value2;
  value->f_c8 = 8;
  value->f_c9 = 0;
  value->f_ca = 0;
  value->f_cb = 0;
  if (object3 == 0)
  {
    entry3 = (void *) gen_arru32_004d9650;
    entry2 = (void *) (&value->f_24);
    if ((gt_ptr_misalign(entry2, 4)) == 0)
    {
      do
      {
        word5 = entry3->f_4_u32;
        word6 = entry3->f_8;
        word7 = entry3->f_c;
        entry2->f_0_u32 = entry3->f_0_u32;
        entry3 = ((void *) entry3) + 0x10;
        entry = ((void *) entry2) + 0x10;
        entry2->f_4_u32 = word5;
        entry2->f_8 = word6;
        entry2->f_c = word7;
        entry2 = (void *) entry;
      }
      while (((void *) entry3) != ((void *) gen_arru32_004d96e0));
    }
    else
    {
      do
      {
        word4 = entry3->f_2;
        word = entry3->f_4;
        word2 = entry3->f_6;
        entry2->f_0 = entry3->f_0;
        entry3 = (void *) (&entry3->f_8);
        entry = (void *) (&entry2->f_8);
        entry2->f_2 = word4;
        entry2->f_4 = word;
        entry2->f_6 = word2;
        entry2 = (void *) entry;
      }
      while (((void *) entry3) != ((void *) gen_arru32_004d96e0));
    }
    entry->f_0 = gen_u8_004d96e0;
  }
  else
  {
    entry2 = (void *) (&value->f_24);
    entry3 = ((GenObj_rem_arg2_e6f827 *)(void *)(((u8 *)(object3)) + (144)));
    if (((gt_ptr_misalign(object3, 4) | gt_ptr_misalign(entry2, 4))) == 0)
    {
      do
      {
        word5 = object3->f_4_u32;
        word6 = object3->f_8;
        word7 = object3->f_c;
        entry2->f_0_u32 = object3->f_0_u32;
        object3 = ((GenObj_rem_arg2_e6f827 *)(void *)(((u8 *)(object3)) + (16)));
        entry = ((GenObj_rem_000eba1c_ptr *)(void *)(((u8 *)(entry2)) + (16)));
        entry2->f_4_u32 = word5;
        entry2->f_8 = word6;
        entry2->f_c = word7;
        entry2 = (void *) entry;
      }
      while (object3 != entry3);
      word4 = object3->f_0;
    }
    else
    {
      do
      {
        word4 = object3->f_2;
        word = object3->f_4;
        word2 = object3->f_6;
        entry2->f_0 = object3->f_0;
        object3 = ((GenObj_rem_arg2_e6f827 *)(void *)(((u8 *)(object3)) + (8)));
        entry = ((GenObj_rem_000eba1c_ptr *)(void *)(((u8 *)(entry2)) + (8)));
        entry2->f_2 = word4;
        entry2->f_4 = word;
        entry2->f_6 = word2;
        entry2 = (void *) entry;
      }
      while (object3 != entry3);
      word4 = object3->f_0;
    }
    entry->f_0 = word4;
  }
  gen_callee_821c39_000eb8b0(((GenObj_rem_arg0_8bdd00 *)(void *)(((u8 *)(value)) + (0xb6))));
  if (value->f_20 == 0)
  {
    word3 = value->f_b7;
  }
  else
  {
    gen_callee_d86c23_000eb814(((GenObj_rem_arg0_8bdd00 *)(void *)(((u8 *)(value)) + (0xb6))), gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x20))));
    word3 = value->f_b7;
  }
  value->f_c9 = word3;
  offset = GT_LOAD_P(GenObj_rem_GenObjNest_000eba1c_1, value->f_cc)->f_0;
  GT_STORE_P(frame.f_30 , (GenCode ) gen_func_000ed2e0);
  frame.f_2c = 0;
  frame.f_28 = gen_callee_88249c_003b4784(offset, offset + (GT_LOAD_P(GenObj_rem_GenObjNest_000eba1c_1, value->f_cc)->f_4 * 0x54), &frame.f_30);
  offset2 = GT_LOAD_P(GenObj_rem_GenObjNest_000eba1c_1, value->f_cc)->f_8;
  GT_STORE_P(frame.f_40 , (GenCode ) gen_func_000ecf08);
  frame.f_3c = 0;
  frame.f_20 = frame.f_28;
  return gen_callee_aecf85_003b4838(offset2, offset2 + (GT_LOAD_P(GenObj_rem_GenObjNest_000eba1c_1, value->f_cc)->f_c * 8), &frame.f_40);
}
