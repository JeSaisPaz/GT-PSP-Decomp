/* GT PSP EBOOT 0x004441c8 - leaf helper */
#include "r8u_t31.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg2_9dd8ff *r8u_t31_004441c8(GenObj_t31_arg0_6aa3d4 *object, u32 *object2, GenObj_t31_arg2_9dd8ff *object3)
{
  u16 word;
  u16 word2;
  u16 word3;
  u16 word4;
  u16 word5;
  u16 word6;
  u32 offset;
  u32 *handle;
  u32 word7;
  u32 word8;
  float fvalue;
  u32 word9;
  u32 word10;
  u32 word11;
  GenObj_t31_004441c8_ptr4 *entry;
  u32 word12;
  GenObj_t31_004441c8_ptr3 *entry2;
  GenObj_t31_004441c8_ptr4 *entry3;
  s32 offset2;
  u32 *handle2;
  u32 word13;
  for (; R8U_A(object2) != R8U_A(object); object = R8U_P(R8U_A((void *) object) + 0xf0))
  {
    if (object3 != 0)
    {
      word7 = object->f_4;
      word8 = object->f_8;
      word10 = object->f_c;
      entry3 = R8U_P(R8U_A((void *) object) + 0x5c);
      object3->f_0 = object->f_0;
      object3->f_4 = word7;
      word7 = object->f_10;
      fvalue = gt_fpu_from_bits(object->f_14);
      object3->f_8 = word8;
      word9 = object->f_18;
      word12 = object->f_1c;
      object3->f_c = word10;
      object3->f_10 = word7;
      word7 = object->f_20;
      word8 = object->f_24;
      word10 = object->f_28;
      object3->f_14 = gt_fpu_bits(fvalue);
      object3->f_20 = word7;
      word11 = object->f_2c;
      object3->f_18 = word9;
      object3->f_24 = word8;
      fvalue = gt_fpu_from_bits(object->f_30);
      object3->f_28 = word10;
      object3->f_1c = word12;
      word10 = object->f_34;
      word7 = object->f_38;
      word8 = object->f_3c;
      word9 = object->f_40;
      object3->f_2c = word11;
      object3->f_38 = word7;
      word11 = object->f_44;
      object3->f_30 = gt_fpu_bits(fvalue);
      object3->f_3c = word8;
      object3->f_34 = word10;
      object3->f_40 = word9;
      word10 = object->f_48;
      word9 = object->f_4c;
      word7 = object->f_50;
      word8 = object->f_54;
      fvalue = gt_fpu_from_bits(object->f_58);
      object3->f_44 = word11;
      object3->f_50 = word7;
      object3->f_48 = word10;
      object3->f_54 = word8;
      object3->f_4c = word9;
      object3->f_58 = gt_fpu_bits(fvalue);
      entry = R8U_P(R8U_A((void *) object3) + 0x5c);
      do
      {
        word7 = entry3->f_4;
        word8 = entry3->f_8;
        word10 = entry3->f_c;
        entry->f_0 = entry3->f_0;
        entry3 = R8U_P(R8U_A((void *) entry3) + 0x10);
        handle2 = R8U_P(R8U_A((void *) entry) + 0x10);
        entry->f_4 = word7;
        entry->f_8 = word8;
        entry->f_c = word10;
        entry = (void *) handle2;
      }
      while (R8U_A(entry3) != (R8U_A((void *) object) + 0x7c));
      entry2 = R8U_P(R8U_A((void *) object3) + 152);
      entry = R8U_P(R8U_A((void *) object) + 152);
      *handle2 = entry3->f_0;
      offset2 = 1;
      word8 = object->f_84;
      word10 = object->f_8c;
      word9 = object->f_88;
      object3->f_80 = object->f_80;
      fvalue = gt_fpu_from_bits(object->f_90);
      word7 = object->f_94;
      object3->f_84 = word8;
      object3->f_8c = word10;
      object3->f_88 = word9;
      object3->f_90 = gt_fpu_bits(fvalue);
      object3->f_94 = word7;
      do
      {
        word7 = entry->f_4;
        word8 = entry->f_8;
        offset2 = offset2 + (-1);
        entry2->f_0 = entry->f_0;
        entry = R8U_P(R8U_A((void *) entry) + 12);
        entry2->f_4 = word7;
        entry2->f_8 = word8;
        entry2 = R8U_P(R8U_A((void *) entry2) + 12);
      }
      while (offset2 != (-1));
      word10 = object->f_b4;
      word13 = object->f_c8;
      word11 = object->f_cc;
      word9 = object->f_c4;
      word7 = object->f_b8;
      word8 = object->f_bc;
      fvalue = gt_fpu_from_bits(object->f_c0);
      object3->f_b0 = object->f_b0;
      object3->f_b4 = word10;
      object3->f_b8 = word7;
      object3->f_bc = word8;
      object3->f_c0 = gt_fpu_bits(fvalue);
      object3->f_c4 = word9;
      offset = (((s32) R8U_A(object3)) + 0xcbU) & 3;
      handle = (u32 *) R8U_P(R8U_P((((s32) R8U_A(object3)) + 0xcbU) - offset));
      *handle = ((*handle) & (((u32) (0xffffffffull << ((offset + 1) * 8))))) | (word13 >> ((3 - offset) * 8));
      word7 = object->f_d0;
      word8 = object->f_d8;
      fvalue = object->f_d4;
      word10 = object->f_dc;
      word = object->f_e0;
      word2 = object->f_e2;
      word3 = object->f_e4;
      word4 = object->f_e6;
      word5 = object->f_e8;
      word6 = object->f_ea;
      offset = ((u32) (R8U_A((void *) object3) + 200)) & 3;
      handle = (u32 *) R8U_P(R8U_P(((s32) (R8U_A((void *) object3) + 200)) - offset));
      *handle = ((*handle) & (((u32) (0xffffffffull >> ((4 - offset) * 8))))) | (word13 << (offset * 8));
      object3->f_d0 = word7;
      object3->f_d8 = word8;
      object3->f_cc = word11;
      object3->f_d4 = fvalue;
      object3->f_dc = word10;
      object3->f_e0 = word;
      object3->f_e2 = word2;
      object3->f_e4 = word3;
      object3->f_e6 = word4;
      object3->f_e8 = word5;
      object3->f_ea = word6;
      word = object->f_ec;
      object3->f_ee = object->f_ee;
      object3->f_ec = word;
    }
    object3 = R8U_P(R8U_A((void *) object3) + 240);
  }

  return object3;
}
