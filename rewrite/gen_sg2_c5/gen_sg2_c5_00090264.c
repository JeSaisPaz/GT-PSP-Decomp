/* GT PSP EBOOT 0x00090264 - leaf helper */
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

s32 gen_sg2_c5_00090264(GenObj_sg2_c5_arg0_2ec340 *object, u32 *object2)
{
  s32 offset;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_sg2_c5_00090264_ptr *entry;
  u32 *handle;
  object = (void *) GT_LOAD_P(void, object->f_0_ptr);
  entry = (void *) object2;
  if (((((u32)(__INTPTR_TYPE__) object2) | ((u32)(__INTPTR_TYPE__) object)) & 3) == 0)
  {
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      object->f_0 = entry->f_0;
      entry = ((void *) entry) + 0x10;
      handle = ((void *) object) + 0x10;
      object->f_4 = word;
      object->f_8 = word2;
      object->f_c = word3;
      object = (void *) handle;
    }
    while (((void *) entry) != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object2) + 32)));
    *handle = entry->f_0;
  }
  else
  {
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      object->f_0 = entry->f_0;
      entry = ((void *) entry) + 0x10;
      object->f_4 = word;
      handle = ((void *) object) + 0x10;
      object->f_8 = word2;
      object->f_c = word3;
      object = (void *) handle;
    }
    while (((void *) entry) != ((u32 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) object2) + 32)));
    *handle = entry->f_0;
  }
  offset = gen_callee_f6fbeb_00090020();
  return ((s32)(__INTPTR_TYPE__) object2) + offset;
}
