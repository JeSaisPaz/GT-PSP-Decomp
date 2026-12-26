/* GT PSP EBOOT 0x00072664 - leaf helper */
#include "gen_sg2_chunk3.h"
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

void gen_sg2_chunk3_00072664(GenObj_sg2_chunk3_arg0_c18674 *object)
{
  GenFrame_00072664 frame;
  GenObj_sg2_chunk3_00072664_ptr *entry;
  GenObj_sg2_chunk3_00072664_ptr2 *entry2;
  s32 offset;
  s32 offset2;
  GenObj_sg2_chunk3_00072664_ptr3 *entry3;
  entry = (void *) (&object->f_4);
  offset = 4;
  object->f_0_u32 = 0;
  do
  {
    offset = offset + (-1);
    entry->f_0 = 0;
    entry->f_4 = 0;
    entry = (void *) (&entry->f_8);
  }
  while (offset != (-1));
  object = (void *) (&object->f_4);
  offset = 0;
  do
  {
    entry = gen_callee_0c0786_0035e344(0x38);
    GT_STORE_P(entry->f_0_ptr3 , (void *) gen_tbl_004bbd38);
    offset2 = 1;
    entry2 = ((void *) entry) + 0xc;
    entry->f_4 = 0;
    entry->f_8 = 0;
    do
    {
      offset2 = offset2 + (-1);
      GT_STORE_P(entry2->f_0_ptr3 , (void *) gen_arru8_005712a4);
      entry2 = (void *) (&entry2->f_4);
    }
    while (offset2 != (-1));
    entry2 = ((void *) entry) + 0x14;
    offset2 = 1;
    do
    {
      offset2 = offset2 + (-1);
      entry2->f_0 = 0;
      entry2->f_4 = 0;
      entry2 = (GenObj_sg2_chunk3_00072664_ptr2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 8);
    }
    while (offset2 != (-1));
    entry->f_24_u8 = 0;
    entry->f_25 = 0;
    GT_STORE_P(entry->f_0_ptr3 , (void *) gen_tbl_004bbcf8);
    entry->f_24 = entry->f_24 & 0xfffeffff;
    GT_STORE_P(entry->f_30 , gen_arru8_005712a4);
    GT_STORE_P(frame.f_3c[0] , gen_callee_0c0786_0035e344(0x10));
    GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, frame.f_3c[0])->f_0 = (s32)(__INTPTR_TYPE__) gen_tbl_004bbd78;
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, frame.f_3c[0]))[1] = 1;
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, frame.f_3c[0]))[3] = (s32)(__INTPTR_TYPE__) entry;
    ((u32 *) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, frame.f_3c[0]))[2] = 1;
    gen_callee_aceece_0038a380(frame.f_3c, entry, entry);
    entry3 = (void *) GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, object->f_4);
    GT_STORE_P(object->f_0_ptr3 , (void *) entry);
    GT_STORE_P(object->f_4_ptr1 , GT_LOAD_P(GenObj_sg2_chunk3_GenObjNest_00072664_1, frame.f_3c[0]));
    GT_STORE_P(frame.f_3c[0] , (void *) entry3);
    if ((((u32)(__INTPTR_TYPE__) entry3) != 0) && ((offset2 = entry3->f_4, entry3->f_4 = offset2 + (-1), offset2 == 1)))
    {
      GT_LOAD_FN(GenVfn_00072664_1, GT_LOAD_P(GenVt_00072664_ptr3, entry3->f_0)->f_8)(entry3);
      offset2 = entry3->f_8;
      entry3->f_8 = offset2 + (-1);
      if (offset2 == 1)
      {
        GT_LOAD_FN(GenVfn_00072664_1, GT_LOAD_P(GenVt_00072664_ptr3, entry3->f_0)->f_c)(entry3);
      }
    }
    offset = offset + 1;
    object = (GenObj_sg2_chunk3_arg0_c18674 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object) + 8);
  }
  while (offset != 5);
  return;
}
