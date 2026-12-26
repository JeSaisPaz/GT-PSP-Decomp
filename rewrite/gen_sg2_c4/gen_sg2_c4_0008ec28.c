/* GT PSP EBOOT 0x0008ec28 - leaf helper */
#include "gen_sg2_c4.h"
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

void gen_sg2_c4_0008ec28(GenObj_sg2_c4_arg0_e60374 *value, s32 value2, s32 value3)
{
  GenFrame_0008ec28 frame;
  s16 state;
  u8 *cursor;
  u32 result;
  GenObj_sg2_c4_0008ec28_tmp3 *entry;
  GenObj_sg2_c4_0008ec28_ptr *entry2;
  GenObj_sg2_c4_0008ec28_tmp4 *entry3;
  u8 *handle;
  void *cursor2;
  void *handle2;
  s32 offset;
  void *cursor3;
  void *cursor4;
  state = value->f_4;
  if (0 < state)
  {
    cursor2 = 0;
    entry3 = ((void *) value) + 0xa08;
    entry = ((void *) value) + 0x988;
    do
    {
      gen_callee_12d87e_002ba178(0x481907ff, entry, 0x20);
      gen_callee_12d87e_002ba178(0x481907ff, entry3, 0x20);
      state = value->f_4;
      cursor2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + 1);
      entry = ((void *) entry) + 0x20;
      entry3 = ((void *) entry3) + 0x20;
    }
    while ((s32)(__INTPTR_TYPE__) cursor2 < state);
  }
  if (0 < value->f_6)
  {
    entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (value->f_560 * 4))) + 0x28))));
    gen_callee_12d87e_002ba178(0x481907ff, (u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (value->f_560 * 0x20))) + 0xa08), 0x20);
    if (value->f_6 < 2)
    {
      state = value->f_4;
    }
    else
    {
      cursor2 = (void *) 1;
      entry3 = (void *) value;
      do
      {
        cursor2 = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) cursor2) + 1);
        cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (entry3->f_562 * 4)))) + 0x28))));
        if (cursor != ((void *) 0x481907ff))
        {
          cursor = (u8 *)(__INTPTR_TYPE__) ((s32) (((u8 *) ((void *) cursor)) - ((u8 *) ((void *) entry))));
        }
        gen_callee_7d3d4e_002ba178(cursor, (GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (entry3->f_562 * 0x20)))) + 0xa08), 0x20);
        entry3 = (GenObj_sg2_c4_0008ec28_tmp4 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry3) + 2);
      }
      while ((s32)(__INTPTR_TYPE__) cursor2 < (s32) value->f_6);
      state = value->f_4;
    }
  }
  if (0 < state)
  {
    entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((GenObj_sg2_c4_arg0_e60374 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) value) + (value->f_558 * 4)))) + 0x18))));
    gen_callee_12d87e_002ba178(0x481907ff, ((u8 *) value) + (value->f_558 * 0x20) + 0x988, 0x20);
    if (1 < value->f_4)
    {
      cursor2 = (void *) 1;
      entry3 = (void *) value;
      do
      {
        cursor2 = cursor2 + 1;
        cursor = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) value) + (entry3->f_55a * 4) + 0x18)));
        if (cursor != ((void *) 0x481907ff))
        {
          cursor = (u8 *) (((u8 *) cursor) - ((u8 *) entry));
        }
        gen_callee_7d3d4e_002ba178(cursor, ((u8 *) value) + (entry3->f_55a * 0x20) + 0x988, 0x20);
        entry3 = (GenObj_sg2_c4_0008ec28_tmp4 *) (((u8 *) entry3) + 2);
      }
      while ((s32)(__INTPTR_TYPE__) cursor2 < (s32) value->f_4);
    }
  }
  GT_STORE_P(frame.f_44 , (GenObj_sg2_c4_0008ec28_ptr *) (((u8 *) value) + 0x50));
  if (0 < value2)
  {
    frame.f_50 = 0;
    entry = (void *) value;
    entry3 = (void *) value;
    cursor2 = value;
    GT_STORE_P(frame.f_40 , value);
    GT_STORE_P(frame.f_3c , value);
    do
    {
      if (entry->f_18 == 0x481907ff)
      {
        entry3->f_788 = 0;
        cursor = (u8 *)(__INTPTR_TYPE__) (frame.f_50 << 5);
        result = entry->f_28;
      }
      else
      {
        cursor = (u8 *)(__INTPTR_TYPE__) (frame.f_50 * 0x20);
        gen_callee_de2feb_fixf3c803_002ba090(entry->f_18, (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) value)) + 0x788, 0x20);
        result = entry->f_28;
      }
      gen_callee_de2feb_fixf3c803_002ba090(result, (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) value)) + 0x808, 0x20);
      gen_callee_de2feb_fixf3c803_002ba090(entry->f_38, (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) value)) + 0x888, 0x20);
      gen_callee_de2feb_fixf3c803_002ba090(entry->f_48, (((u32)(__INTPTR_TYPE__) cursor) + ((u32)(__INTPTR_TYPE__) value)) + 0x908, 0x20);
      if (0 < value3)
      {
        offset = 0;
        entry2 = (GenObj_sg2_c4_0008ec28_ptr *) (((u8 *) GT_LOAD_P(GenObj_sg2_c4_0008ec28_ptr, frame.f_44)) + 8);
        cursor3 = cursor2 + 0xa88;
        cursor = ((u8 *) GT_LOAD_P(GenObj_sg2_c4_arg0_e60374, frame.f_3c)) + 0x1a88;
        cursor4 = ((u8 *) GT_LOAD_P(GenObj_sg2_c4_arg0_e60374, frame.f_40)) + 0x1288;
        do
        {
          gen_callee_de2feb_002ba090(entry2->f_0, cursor4, 0x20);
          gen_callee_de2feb_002ba090(entry2->f_200, cursor, 0x20);
          gen_callee_de2feb_002ba090(entry2->f_100, cursor3, 0x20);
          offset = offset + 1;
          cursor4 = cursor4 + 0x20;
          cursor = cursor + 0x20;
          cursor3 = cursor3 + 0x20;
          entry2 = (GenObj_sg2_c4_0008ec28_ptr *) (((u8 *) entry2) + 4);
        }
        while (value3 != offset);
      }
      cursor2 = cursor2 + 0x200;
      frame.f_50 = frame.f_50 + 1;
      GT_STORE_P(frame.f_3c , (GenObj_sg2_c4_arg0_e60374 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c4_arg0_e60374, frame.f_3c)) + 0x200));
      entry = (GenObj_sg2_c4_0008ec28_tmp3 *) (((u8 *) entry) + 4);
      GT_STORE_P(frame.f_40 , (GenObj_sg2_c4_arg0_e60374 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c4_arg0_e60374, frame.f_40)) + 0x200));
      GT_STORE_P(frame.f_44 , (GenObj_sg2_c4_0008ec28_ptr *) (((u8 *) GT_LOAD_P(GenObj_sg2_c4_0008ec28_ptr, frame.f_44)) + 0x40));
      entry3 = (GenObj_sg2_c4_0008ec28_tmp4 *) (((u8 *) entry3) + 0x20);
    }
    while (value2 != frame.f_50);
  }
  return;
}
