/* GT PSP EBOOT 0x00090f64 - leaf helper */
#include "gen_sg2_c5.h"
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

u32 gen_sg2_c5_00090f64(GenObj_sg2_c5_arg0_2db8fe *object, GenObj_sg2_c5_arg1_61f7fe *value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7)
{
  void *cursor;
  void *cursor2;
  void *cursor3;
  void *cursor4;
  void *cursor5;
  void *cursor6;
  void *cursor7;
  s32 word;
  s32 word2;
  s32 word3;
  s32 word4;
  s32 word5;
  void *handle;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  void *handle6;
  void *handle7;
  u32 word6;
  u32 word7;
  u32 word8;
  u32 word9;
  u32 word10;
  u32 word11;
  s32 offset;
  GenObj_sg2_c5_00090f64_ptr *entry;
  u32 offset2;
  u32 word12;
  s32 offset3;
  u8 word13;
  word13 = 0;
  if (((s8) object->f_18) == '\0')
  {
    offset3 = object->f_c;
    offset2 = object->f_4;
    word13 = 0x20 < ((s32) (offset2 - offset3));
    offset = offset2 - offset3;
    if (word13)
    {
      cursor = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 3)) & 3);
      cursor2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 7)) & 3);
      offset = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 7)) - ((s32)(__INTPTR_TYPE__) cursor2)));
      handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) & 3);
      cursor3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 0xb)) & 3);
      word = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 0xb)) - ((s32)(__INTPTR_TYPE__) cursor3)));
      cursor4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value2) + 0xf)) & 3);
      word2 = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0xf))) - ((s32)(__INTPTR_TYPE__) cursor4)));
      cursor5 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0x13))) & 3);
      word3 = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0x13))) - ((s32)(__INTPTR_TYPE__) cursor5)));
      cursor6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0x17))) & 3);
      word4 = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0x17))) - ((s32)(__INTPTR_TYPE__) cursor6)));
      cursor7 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c5_arg1_61f7fe *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value2) + 0x1b))) & 3);
      word5 = *((s32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x1b)))) - ((s32)(__INTPTR_TYPE__) cursor7)));
      handle2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x4)))) & 3);
      word6 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x4)))) - ((u8 *) handle2)));
      entry = (void *) (offset3 + GT_LOAD_P(u8, object->f_0));
      word12 = value2->f_1c;
      handle3 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x8)))) & 3);
      word7 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x8)))) - ((u8 *) handle3)));
      handle4 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0xc)))) & 3);
      word8 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0xc)))) - ((u8 *) handle4)));
      handle5 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x10)))) & 3);
      word9 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x10)))) - ((u8 *) handle5)));
      handle6 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x14)))) & 3);
      word10 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x14)))) - ((u8 *) handle6)));
      handle7 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x18)))) & 3);
      word11 = *((u32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x18)))) - ((u8 *) handle7)));
      GT_STORE_P(entry->f_0 , (void *)(__INTPTR_TYPE__) (((((*((s32 *) (((u8 *) (((GenObj_sg2_c5_arg1_61f7fe *) ((void *) value2 + 0x3)))) - ((u8 *) cursor)))) << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor))) * 8)) | (offset2 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle))) * 8))))) | ((*((u32 *) (((u8 *) value2) - ((u8 *) handle)))) >> (((s32)(__INTPTR_TYPE__) handle) * 8))));
      GT_STORE_P(entry->f_4 , (void *)(__INTPTR_TYPE__) ((((offset << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor2))) * 8)) | (((u32)(__INTPTR_TYPE__) value2) & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor2 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle2))) * 8))))) | (word6 >> (((s32)(__INTPTR_TYPE__) handle2) * 8))));
      GT_STORE_P(entry->f_8 , (void *)(__INTPTR_TYPE__) ((((word << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor3))) * 8)) | (value3 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor3 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle3))) * 8))))) | (word7 >> (((s32)(__INTPTR_TYPE__) handle3) * 8))));
      GT_STORE_P(entry->f_c , (void *)(__INTPTR_TYPE__) ((((word2 << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor4))) * 8)) | (value4 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor4 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle4))) * 8))))) | (word8 >> (((s32)(__INTPTR_TYPE__) handle4) * 8))));
      GT_STORE_P(entry->f_10 , (void *)(__INTPTR_TYPE__) ((((word3 << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor5))) * 8)) | (value5 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor5 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle5))) * 8))))) | (word9 >> (((s32)(__INTPTR_TYPE__) handle5) * 8))));
      GT_STORE_P(entry->f_14 , (void *)(__INTPTR_TYPE__) ((((word4 << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor6))) * 8)) | (value6 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor6 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle6))) * 8))))) | (word10 >> (((s32)(__INTPTR_TYPE__) handle6) * 8))));
      GT_STORE_P(entry->f_18 , (void *)(__INTPTR_TYPE__) ((((word5 << (((s32) (3 - ((s32)(__INTPTR_TYPE__) cursor7))) * 8)) | (value7 & (((u32) (0xffffffffull >> (((s32)(__INTPTR_TYPE__) (cursor7 + 1)) * 8)))))) & (((u32) (0xffffffffull << (((s32) (4 - ((s32)(__INTPTR_TYPE__) handle7))) * 8))))) | (word11 >> (((s32)(__INTPTR_TYPE__) handle7) * 8))));
      entry->f_1c = word12;
      offset = object->f_c;
      object->f_8 = object->f_8 + 1;
      object->f_c = offset + 0x20;
      offset = object->f_4 - (offset + 0x20);
    }
    if (0x1f < offset)
    {
      return (u8) (word13);
    }
    object->f_10 = object->f_8;
    gen_callee_742164_00090ec4(object);
  }
  return (u8) (word13);
}
