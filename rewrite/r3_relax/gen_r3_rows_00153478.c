/* GT PSP EBOOT 0x00153478 - leaf helper */
#include "r3_relax.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r3_rows_00153478(GenObj_r3_rows_arg0_9ffe27 *object, u32 value2, s32 value3)
{
  s8 state;
  u8 word;
  s32 offset;
  u32 word2;
  s16 state2;
  s32 offset2;
  GenObj_r3_rows_00153478_ptr2 *entry;
  s32 offset3;
  GenObj_r3_rows_00153478_ptr3 *entry2;
  GenObj_r3_rows_00153478_ptr4 *entry3;
  u8 *handle2;
  (void) value2;
  if (value3 == (-1))
  {
    value3 = 0;
  }
  object->f_0 = 2;
  if (object->f_11c == '\0')
  {
    object->f_11c = gen_u8_004da69c;
  }
  if (object->f_112 == '\0')
  {
    object->f_112 = gen_u8_004da69d;
    state = object->f_29;
  }
  else
  {
    state = object->f_29;
  }
  if ((state == '\0') && (object->f_1 != '\x04'))
  {
    if (object->f_128 == '\x01')
    {
      object->f_29 = 0x1e;
    }
    else
      if (object->f_128 == '\x02')
    {
      object->f_29 = 0x32;
    }
    else
    {
      object->f_29 = 100;
    }
  }
  offset2 = gen_callee_001459f8(object);
  if (offset2 == 0)
  {
    state = object->f_1;
  }
  else
  {
    gen_callee_00145a18(object);
    state = object->f_1;
  }
  if (state == '\b')
  {
    object->f_a8 = 5;
  }
  if (state == '\a')
  {
    object->f_129 = 8;
    object->f_12b = 0x19;
  }
  if (state == '\x03')
  {
    object->f_11c = 0;
    object->f_112 = 0;
  }
  if (state == '\x02')
  {
    object->f_15a = 1;
    object->f_11c = 0;
    object->f_112 = 0;
    if ((value3 - 2U) < 2)
    {
      object->f_a8 = 3;
      object->f_66_u16 = object->f_66 + ((u16) gen_u16_004da710);
      object->f_7e_u16 = object->f_7e + ((u16) gen_u16_004da710);
      object->f_92 = object->f_92 + gen_u8_004ef652;
      object->f_93 = object->f_93 + gen_u8_004ef652;
      object->f_9a_u16 = object->f_9a + ((u16) gen_u16_004da711);
      object->f_9c_u16 = object->f_9c + ((u16) gen_u16_004da711);
      object->f_94 = object->f_94 + gen_u8_004ef651;
      object->f_95 = object->f_95 + gen_u8_004ef651;
      object->f_68 = (u16) gen_u16_004da70f;
      object->f_80 = (u16) gen_u16_004da70e;
    }
    state2 = object->f_12;
  }
  else
  {
    state2 = object->f_12;
  }
  if (state2 == 0)
  {
    object->f_12 = object->f_10 / 2;
    state2 = object->f_14;
  }
  else
  {
    state2 = object->f_14;
  }
  if (state2 == 0)
  {
    object->f_14 = object->f_10 / 2;
  }
  word2 = gen_data_00487494;
  state = object->f_182;
  if (state == '\0')
  {
    object->f_19c = gen_data_00487494;
    object->f_1a2 = gen_data_0048748c;
    object->f_1a1 = (u8) (((u16) gen_u16_00487498) >> 8);
    object->f_1a7 = (u8) (((u16) gen_u16_00487490) >> 8);
    object->f_182 = 6;
    object->f_1a0 = (u8) gen_u16_00487498;
    object->f_1a6 = (u8) gen_u16_00487490;
  }
  if (object->f_195 == '\0')
  {
    object->f_190 = word2;
    object->f_196 = gen_data_0048748c;
    object->f_195 = (u8) (((u16) gen_u16_00487498) >> 8);
    object->f_19b = (u8) (((u16) gen_u16_00487490) >> 8);
    object->f_181 = 6;
    object->f_194 = (u8) gen_u16_00487498;
    object->f_19a = (u8) gen_u16_00487490;
    state = object->f_1aa;
  }
  else
  {
    state = object->f_1aa;
  }
  if (state == '\0')
  {
    object->f_1aa = 100;
    state = object->f_1ab;
  }
  else
  {
    state = object->f_1ab;
  }
  if (state == '\0')
  {
    object->f_1ab = 0x3c;
  }
  object->f_1ff = 1;
  offset2 = 0;
  object->f_207 = 2;
  object->f_1e0 = 1;
  entry2 = ((void *) object) + 0x210;
  object->f_1f2 = 1;
  object->f_1f3 = 1;
  object->f_1f4 = 1;
  object->f_1f5 = 1;
  object->f_1fd = 1;
  object->f_1fe = 1;
  object->f_1f6 = 2;
  object->f_204 = 2;
  object->f_205 = 2;
  object->f_206 = 2;
  do
  {
    offset3 = 10;
    entry = (void *) entry2;
    do
    {
      offset3 = offset3 + 1;
      if (entry->f_6e == '\0')
      {
        entry->f_6e = 100;
      }
      entry = ((void *) entry) + 1;
    }
    while (offset3 != 0xf);
    if (entry2->f_73 == '\0')
    {
      entry2->f_73 = 0x46;
    }
    offset2 = offset2 + 1;
    entry2 = ((void *) entry2) + 0xc0;
  }
  while (offset2 != 6);
  entry2 = ((void *) object) + 0x210;
  if (object->f_288 == '\0')
  {
    object->f_288 = object->f_274;
    state = object->f_289;
  }
  else
  {
    state = object->f_289;
  }
  if (state == '\0')
  {
    object->f_289 = object->f_275;
    state = object->f_28a;
  }
  else
  {
    state = object->f_28a;
  }
  if (state == '\0')
  {
    object->f_28a = object->f_27d;
  }
  offset2 = 0;
  do
  {
    if (entry2->f_2 == '\0')
    {
      entry2->f_2 = 0x2d;
    }
    if (entry2->f_c == '\0')
    {
      entry2->f_c = 6;
      entry3 = (void *) gen_arru8_004da1ac;
      handle2 = gen_arru8_004da1a4;
      entry = (void *) entry2;
      offset = 0;
      do
      {
        word = entry3->f_0;
        entry3 = ((void *) entry3) + 1;
        entry->f_50 = word;
        word = *handle2;
        handle2 = ((void *) handle2) + 1;
        entry->f_56 = word;
        entry = ((void *) entry) + 1;
        offset = offset + 1;
      }
      while (offset != 6);
    }
    offset3 = 0;
    entry = (void *) entry2;
    entry3 = (void *) object;
    do
    {
      offset3 = offset3 + 1;
      if (entry->f_64 == '\0')
      {
        entry->f_64 = entry3->f_274;
      }
      entry = ((void *) entry) + 1;
      entry3 = ((void *) entry3) + 1;
    }
    while (offset3 != 0x20);
    offset2 = offset2 + 1;
    entry2 = ((void *) entry2) + 0xc0;
  }
  while (offset2 != 6);
  return;
}
