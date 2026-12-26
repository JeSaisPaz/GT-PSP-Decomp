/* GT PSP EBOOT 0x00013b10 - leaf helper */
#include "gen_sg2_c1.h"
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

u32 *gen_sg2_c1_00013b10(GenObj_sg2_c1_arg0_8fbd03 *object, GenObj_sg2_c1_arg1_cd63f9 *object2)
{
  u32 word;
  u32 offset;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 *handle;
  GenObj_sg2_c1_00013b10_ptr3 *entry;
  GenObj_sg2_c1_00013b10_ptr3 *entry2;
  u32 *handle2;
  u32 *handle3;
  s32 offset2;
  s32 state;
  handle3 = ((void *) object2) + 8;
  object2->f_0 = object->f_0;
  offset2 = 0;
  state = object->f_10;
  object2->f_4 = state;
  do
  {
    if (offset2 < state)
    {
      offset = offset2 + object->f_c;
      if (99 < offset)
      {
        offset = offset - 100;
      }
      entry2 = (GenObj_sg2_c1_00013b10_ptr3 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) object) + ((s32) ((offset * 0x25) * 4)))) + 20);
      handle2 = ((void *) entry2) + 0x90;
      entry = (void *) handle3;
      if (((((u32)(__INTPTR_TYPE__) entry2) | ((u32)(__INTPTR_TYPE__) handle3)) & 3) == 0)
      {
        do
        {
          word = entry2->f_4;
          word2 = entry2->f_8;
          word3 = entry2->f_c;
          entry->f_0 = entry2->f_0;
          entry2 = ((void *) entry2) + 0x10;
          handle = ((void *) entry) + 0x10;
          entry->f_4 = word;
          entry->f_8 = word2;
          entry->f_c = word3;
          entry = (void *) handle;
        }
        while (((void *) entry2) != handle2);
        *handle = entry2->f_0;
      }
      else
      {
        do
        {
          word = entry2->f_0;
          word2 = entry2->f_4;
          word3 = entry2->f_8;
          word4 = entry2->f_c;
          entry2 = ((void *) entry2) + 0x10;
          entry->f_0 = word;
          entry->f_4 = word2;
          handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 16);
          entry->f_8 = word3;
          entry->f_c = word4;
          entry = (void *) handle;
        }
        while (((void *) entry2) != handle2);
        *handle = entry2->f_0;
      }
    }
    offset2 = offset2 + 1;
    handle3 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle3) + 148);
  }
  while (offset2 != 100);
  return handle3;
}
