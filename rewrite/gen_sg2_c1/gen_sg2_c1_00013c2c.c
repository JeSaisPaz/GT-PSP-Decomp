/* GT PSP EBOOT 0x00013c2c - leaf helper */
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

u32 *gen_sg2_c1_00013c2c(GenObj_sg2_c1_arg0_f09718 *object, GenObj_sg2_c1_arg1_cd63f9 *object2)
{
  GenFrame_00013c2c frame;
  s32 state;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_sg2_c1_00013c2c_ptr *entry;
  u32 *handle;
  GenObj_sg2_c1_00013c2c_ptr *entry2;
  s32 offset;
  u32 *handle2;
  gen_callee_2a569e_00013988(object);
  gen_callee_31d2e3_00013960(object);
  handle2 = ((void *) object2) + 8;
  offset = 0;
  object->f_0 = object2->f_0;
  state = object2->f_4;
  do
  {
    if (offset < state)
    {
      entry = (void *) handle2;
      entry2 = (void *) frame.f_bc;
      if ((((u32)(__INTPTR_TYPE__) handle2) & 3) == 0)
      {
        do
        {
          word = entry->f_4;
          word2 = entry->f_8;
          word3 = entry->f_c;
          entry2->f_0 = entry->f_0;
          entry = ((void *) entry) + 0x10;
          handle = ((void *) entry2) + 0x10;
          entry2->f_4 = word;
          entry2->f_8 = word2;
          entry2->f_c = word3;
          entry2 = (void *) handle;
        }
        while (((void *) entry) != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 144)));
        *handle = entry->f_0;
      }
      else
      {
        do
        {
          word = entry->f_4;
          word2 = entry->f_8;
          word3 = entry->f_c;
          entry2->f_0 = entry->f_0;
          entry = ((void *) entry) + 0x10;
          entry2->f_4 = word;
          handle = ((void *) entry2) + 0x10;
          entry2->f_8 = word2;
          entry2->f_c = word3;
          entry2 = (void *) handle;
        }
        while (((void *) entry) != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 144)));
        *handle = entry->f_0;
      }
      entry = (GenObj_sg2_c1_00013c2c_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) ((u8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) object) + 4)) + ((object->f_8 * 0x25) * 4)))) + 16);
      entry2 = (void *) frame.f_bc;
      do
      {
        word = entry2->f_4;
        word2 = entry2->f_8;
        word3 = entry2->f_c;
        entry->f_0 = entry2->f_0;
        entry2 = (GenObj_sg2_c1_00013c2c_ptr *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry2) + 16);
        handle = (void *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) entry) + 16);
        entry->f_4 = word;
        entry->f_8 = word2;
        entry->f_c = word3;
        entry = (void *) handle;
      }
      while (((void *) entry2) != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) frame.f_bc) + 144)));
      *handle = entry2->f_0;
      gen_callee_b58e7d_00385dd4((GenObj_sg2_c1_arg0_f09718 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object) + 4), 1);
    }
    offset = offset + 1;
    handle2 = (u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) handle2) + 148);
  }
  while (offset != 100);
  return handle2;
}
