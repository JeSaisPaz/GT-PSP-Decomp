/* GT PSP EBOOT 0x0007eb20 - leaf helper */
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

GenObj_sg2_chunk3_arg0_47d9ad *gen_sg2_chunk3_0007eb20(GenObj_sg2_chunk3_arg0_47d9ad *object, GenObj_sg2_chunk3_arg1_062b30 *value2, s8 *object3)
{
  GenFrame_0007eb20 frame;
  u32 offset;
  GenObj_sg2_chunk3_0007eb20_tmp2 *entry;
  s32 offset2;
  GenObj_sg2_chunk3_0007eb20_ptr *entry2;
  void *handle;
  GenObj_sg2_chunk3_0007eb20_ptr2 *entry3;
  GenObj_sg2_chunk3_0007eb20_ptr3 *entry4;
  s32 offset3;
  GenObj_sg2_chunk3_0007eb20_tmp6 *entry5;
  GenObj_sg2_chunk3_0007eb20_tmp2 *entry6;
  if (((u32)(__INTPTR_TYPE__) object3) != 0)
  {
    if ((*object3) == '\0')
    {
      object->f_0_u32 = 0;
      goto label_1;
    }
    if (GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp2, value2->f_c)->f_4c != 0)
    {
      entry6 = gen_callee_1b79a5_00099d64(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value2) + 0xc)))) + 0x4c))));
      if (((u32)(__INTPTR_TYPE__) entry6) == 0)
      {
        object->f_0_u32 = 0;
        goto label_1;
      }
      offset3 = entry6->f_98;
      if (offset3 < 1)
      {
        object->f_0_u32 = 0;
        goto label_1;
      }
      entry4 = GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_ptr3, entry6->f_9c);
      entry6 = 0;
      entry5 = GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp6, entry4->f_0);
      while (1)
      {
        entry = ((void *) entry6) + 1;
        entry4 = ((void *) entry4) + 4;
        offset2 = gen_callee_432b19_00331fd8(GT_LOAD_P(u8, entry5->f_4), object3);
        if (offset2 == 0)
        {
          entry = GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp2, value2->f_c);
          gen_callee_968788_00347114(gt_fpu_from_bits(entry->f_140), gt_fpu_from_bits(entry->f_144), gt_fpu_from_bits(entry->f_148), ((void *) entry) + 0x130, frame.f_60);
          entry2 = gen_callee_0c0786_0035e344(0x60);
          GT_STORE_P(entry2->f_0 , gen_tbl_004bd488);
          entry4 = (void *) (&entry2->f_50);
          gen_callee_2d8359_0034a734(((void *) entry2) + 0x10, frame.f_60);
          entry2->f_50 = 0;
          entry2->f_54 = 0;
          entry2->f_58 = 0;
          frame.f_70[0] = 0;
          entry = (void *) GT_LOAD_P(void, entry2->f_54_ptr);
          offset = entry5->f_8 * 3;
          handle = (void *)(__INTPTR_TYPE__) (((u32) (((s32) (((s32)(__INTPTR_TYPE__) ((void *) entry)) - entry2->f_50)) >> 2)));
          if (offset < ((u32)(__INTPTR_TYPE__) handle))
          {
            gen_callee_062736_003a11c0(entry4, entry2->f_50 + (entry5->f_8 * 0xc), entry);
            entry = (void *) GT_LOAD_P(void, entry5->f_8_ptr);
          }
          else
          {
            gen_callee_ccd0e8_fix3c87b0_003a1470(entry4, entry, offset - ((s32)(__INTPTR_TYPE__) handle), frame.f_70);
            entry = (void *) GT_LOAD_P(void, entry5->f_8_ptr);
          }
          if (((u32)(__INTPTR_TYPE__) entry) < 1)
          {
            GT_STORE_P(object->f_0_ptr3 , (void *) entry2);
          }
          else
          {
            offset2 = 0;
            offset3 = 0;
            entry = (void *) entry5;
            do
            {
              offset2 = offset2 + 1;
              *((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp6, entry4->f_0)) + offset3)) = entry->f_c;
              *((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp6, entry4->f_0)) + offset3))) + 4)) = entry->f_10;
              entry3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 0x14);
              entry = (GenObj_sg2_chunk3_0007eb20_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 0xc);
              *((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp6, entry4->f_0)) + offset3))) + 8)) = entry3->f_0;
              offset3 = offset3 + 0xc;
            }
            while (offset2 < entry5->f_8);
            GT_STORE_P(object->f_0_ptr3 , (void *) entry2);
          }
          entry3 = gen_callee_0c0786_0035e344(0x10);
          entry3->f_4 = 1;
          GT_STORE_P(entry3->f_0_ptr3 , (void *) gen_tbl_004bd4a8);
          entry3->f_8 = 1;
          GT_STORE_P(entry3->f_c_ptr1 , entry2);
          GT_STORE_P(object->f_4_ptr3 , (void *) entry3);
          gen_callee_aceece_0038a380((GenObj_sg2_chunk3_arg0_47d9ad *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object) + 4), entry2, entry2);
          return object;
        }
        if (((u32)(__INTPTR_TYPE__) entry) == ((u32) offset3))
          break;
        entry5 = GT_LOAD_P(GenObj_sg2_chunk3_0007eb20_tmp6, entry4->f_0);
      }

    }
  }
  object->f_0_u32 = 0;
  label_1:
  object->f_4_u32 = 0;

  return object;
}
