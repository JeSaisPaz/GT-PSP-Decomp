/* GT PSP EBOOT 0x002fc484 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fc484(GenObj_2c_retry_arg0_840111 *object, GenObj_2c_retry_arg1_9ea373 *value2, GenObj_2c_retry_arg2_c76783 *object3, GenObj_2c_retry_arg3_dcc0bc *object4, GenObj_2c_retry_arg4_5f8e73 *object5, GenObj_2c_retry_arg4_5f8e73 *object6, u16 value7, s8 value8, s8 value9, u16 value10, s8 value11)
{
  GenFrame_002fc484 frame;
  u16 word;
  u16 word2;
  s32 offset;
  u16 word3;
  object->f_0 = object4->f_0;
  object->f_4 = object4->f_4;
  object->f_8 = object4->f_8;
  object->f_c = object4->f_c;
  object->f_20 = object3->f_0;
  object->f_24 = object3->f_4;
  object->f_28 = object3->f_8;
  if (object5 == 0)
  {
    object->f_38 = GenBitsF32((u32) 0);
    object->f_40 = GenBitsF32((u32) 0);
    object->f_3c = GenBitsF32((u32) 0);
  }
  else
  {
    object->f_38 = GenBitsF32((u32) object5->f_0);
    object->f_3c = GenBitsF32((u32) object5->f_4);
    object->f_40 = GenBitsF32((u32) object5->f_8);
  }
  object->f_80 = 0;
  object->f_88 = 0;
  object->f_84 = 0;
  object->f_8c = 0;
  object->f_94 = 0;
  object->f_90 = 0;
  for (offset = 1; offset != 0; offset = offset + (-1))
  {
  }

  word = 0x10;
  if (value8 == '\0')
  {
    word = 0;
  }
  word2 = 0x20;
  if (value9 == '\0')
  {
    word2 = 0;
  }
  word3 = 0x80;
  if (value11 != '\0')
  {
    word3 = 0;
  }
  GT_STORE_P(object->f_d8_ptr1 , value2);
  object->f_e2 = ((word3 | word2) | (value7 & 0xff)) | word;
  object->f_ec = 0xffff;
  object->f_d0 = 0xffffffff;
  object->f_ea = 0xffff;
  object->f_e0 = value10;
  object->f_d4 = 0;
  object->f_dc = 0;
  frame.f_4c = value2->f_24;
  frame.f_44 = value2->f_2c;
  frame.f_48 = value2->f_28;
  frame.f_30 = gen_callee_863b71_003aa278(object, &frame.f_4c);
  gen_callee_056574_003a8284(frame.f_40, (s32) frame.f_30, (s32) (((u64) frame.f_30) >> 0x20));
  gen_callee_0c6083_00442508(&object->f_20, frame.f_40);
  object->f_e6 = 0x7fff;
  gen_callee_2838ca_002faa88(object);
  if (object6 == 0)
  {
    frame.f_58 = 0;
    frame.f_54 = 0;
    frame.f_50 = 0;
  }
  else
  {
    frame.f_50 = object6->f_8;
    frame.f_58 = object6->f_0;
    frame.f_54 = object6->f_4;
  }
  gen_callee_f9de92_002fab98(object, &frame.f_58);
  gen_callee_3c942b_003015ec(((void *) object) + 0xb0);
  gen_callee_98dd79_002fbcf4(object);
  return;
}
