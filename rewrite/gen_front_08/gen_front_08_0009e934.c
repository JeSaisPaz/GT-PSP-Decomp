/* GT PSP EBOOT 0x0009e934 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009e934(GenObj_front_08_arg0_479f35 *value, GenObj_front_08_arg1_b293d0 *object2)
{
  s32 offset;
  u32 word;
  u32 word2;
  GenObj_front_08_arg1_b293d0 *entry;
  u32 *handle;
  u32 word3;
  word3 = 0;
  gen_callee_763173_003304e0(value->f_4 + 4);
  if (value->f_8 == 0)
  {
    offset = value->f_4;
  }
  else
  {
    if (value->f_78 == '\0')
    {
      entry = (void *) (((void *) value) + 0x10);
      do
      {
        word3 = entry->f_4;
        word = entry->f_8;
        word2 = entry->f_c;
        object2->f_0 = entry->f_0;
        entry = ((void *) entry) + 0x10;
        handle = ((void *) object2) + 0x10;
        object2->f_4 = word3;
        object2->f_8 = word;
        object2->f_c = word2;
        object2 = (void *) handle;
      }
      while (((void *) entry) != ((void *) (((void *) value) + 0x40)));
      word = entry->f_0;
    }
    else
    {
      entry = (void *) (((void *) value) + 0x44);
      do
      {
        word3 = entry->f_4;
        word = entry->f_8;
        word2 = entry->f_c;
        object2->f_0 = entry->f_0;
        entry = ((void *) entry) + 16;
        handle = ((void *) object2) + 16;
        object2->f_4 = word3;
        object2->f_8 = word;
        object2->f_c = word2;
        object2 = (void *) handle;
      }
      while (((void *) entry) != ((void *) (((void *) value) + 0x74)));
      word = entry->f_0;
    }
    word3 = 1;
    *handle = word;
    offset = value->f_4;
  }
  gen_callee_811320_0033057c(offset + 4);
  return word3;
}
