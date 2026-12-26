/* GT PSP EBOOT 0x000901a0 - leaf helper */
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

s32 gen_sg2_c4_000901a0(GenObj_sg2_c4_arg0_2ec340 *object, u32 *object2)
{
  u32 word;
  s32 offset;
  u32 word2;
  u32 word3;
  u32 word4;
  u32 *handle;
  GenObj_sg2_c4_000901a0_ptr2 *entry;
  u32 *handle2;
  object = (void *) GT_LOAD_P(void, object->f_0_ptr);
  handle2 = ((void *) object) + 0x20;
  entry = (void *) object2;
  if (((((u32)(__INTPTR_TYPE__) object) | ((u32)(__INTPTR_TYPE__) object2)) & 3) == 0)
  {
    do
    {
      word = object->f_4;
      word2 = object->f_8;
      word3 = object->f_c;
      entry->f_0 = object->f_0;
      object = ((void *) object) + 0x10;
      handle = ((void *) entry) + 0x10;
      entry->f_4 = word;
      entry->f_8 = word2;
      entry->f_c = word3;
      entry = (void *) handle;
    }
    while (((void *) object) != handle2);
    *handle = object->f_0;
  }
  else
  {
    do
    {
      word = object->f_0;
      word2 = object->f_4;
      word3 = object->f_8;
      word4 = object->f_c;
      object = ((void *) object) + 0x10;
      entry->f_0 = word;
      entry->f_4 = word2;
      handle = ((void *) entry) + 0x10;
      entry->f_8 = word3;
      entry->f_c = word4;
      entry = (void *) handle;
    }
    while (((void *) object) != handle2);
    *handle = object->f_0;
  }
  offset = gen_callee_f6fbeb_00090020();
  return ((s32)(__INTPTR_TYPE__) object2) + offset;
}
