/* GT PSP EBOOT 0x0008f4c4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008f4c4(GenObj_front_08_arg0_d566f8 *object)
{
  s32 offset;
  u32 word;
  s8 word2;
  u32 word3;
  s8 word4;
  u32 word5;
  GenObj_front_08_0008f4c4_ptr *entry;
  GenObj_front_08_0008f4c4_ptr4 *entry2;
  GenObj_front_08_0008f4c4_ptr3 *entry3;
  GenObj_front_08_0008f4c4_ptr4 *entry4;
  s32 offset2;
  gen_callee_2ee99a_003304ec(((void *) object) + 4);
  offset2 = 0;
  word4 = object->f_0;
  word2 = object->f_2;
  object->f_2 = word4;
  object->f_0 = word2;
  if ('\0' < object->f_3)
  {
    while (1)
    {
      offset = (offset2 * 1000) + (word2 * 0x14c);
      entry2 = ((void *) (((void *) (((void *) object) + (offset2 * 1000))) + (word4 * 0x14c))) + 0x38;
      entry4 = ((void *) (((void *) object) + offset)) + 0x38;
      do
      {
        entry3 = (void *) entry4;
        entry = (void *) entry2;
        word = entry3->f_4;
        word3 = entry3->f_8;
        word5 = entry3->f_c;
        entry->f_0 = entry3->f_0;
        entry4 = ((void *) entry3) + 0x10;
        entry->f_4 = word;
        entry->f_8 = word3;
        entry->f_c = word5;
        entry2 = (void *) (&entry->f_10);
      }
      while (entry4 != (((void *) (((void *) object) + offset)) + 0x178));
      word = entry4->f_0;
      word3 = entry3->f_14;
      entry->f_18 = entry3->f_18;
      offset2 = offset2 + 1;
      entry->f_10 = word;
      entry->f_14 = word3;
      word2 = object->f_0;
      if (object->f_3 <= offset2)
        break;
      word4 = object->f_2;
    }

    word4 = object->f_2;
  }
  entry4 = ((void *) (((void *) object) + (word2 * 0x26d0))) + 0xfd8;
  entry2 = ((void *) (((void *) object) + (word4 * 0x26d0))) + 0xfd8;
  do
  {
    word = entry4->f_4;
    word3 = entry4->f_8;
    word5 = entry4->f_c;
    entry2->f_0 = entry4->f_0;
    entry4 = ((void *) entry4) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word3;
    entry2->f_c = word5;
    entry2 = ((void *) entry2) + 0x10;
  }
  while (entry4 != (((void *) (((void *) object) + (word2 * 0x26d0))) + 0x36a8));
  gen_callee_e9c6e0_00330584(((GenObj_front_08_arg0_d566f8 *) ((void *) object + 0x4)));
  return;
}
