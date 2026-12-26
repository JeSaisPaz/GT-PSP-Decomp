/* GT PSP EBOOT 0x00090098 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_5e3cf8 *gen_front_08_00090098(GenObj_front_08_arg0_5e3cf8 *object, GenObj_front_08_arg1_2ec340 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_08_00090098_ptr *entry;
  u32 *handle;
  u32 *handle2;
  object2 = (void *) GT_LOAD_P(void, object2->f_0_ptr);
  handle2 = ((void *) object2) + 0x20;
  entry = GT_LOAD_P(GenObj_front_08_00090098_ptr, object->f_0);
  do
  {
    word = object2->f_4;
    word2 = object2->f_8;
    word3 = object2->f_c;
    entry->f_0 = object2->f_0;
    object2 = ((void *) object2) + 0x10;
    handle = ((void *) entry) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    entry = (void *) handle;
  }
  while (((void *) object2) != handle2);
  *handle = object2->f_0;
  return object;
}
