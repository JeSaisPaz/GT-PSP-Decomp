/* GT PSP EBOOT 0x0009ea64 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009ea64(GenObj_front_08_arg0_22f541 *value, GenObj_front_08_arg1_b293d0 *object2)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_08_arg1_b293d0 *entry;
  u32 *handle;
  u32 *handle2;
  gen_callee_763173_003304e0(value->f_4 + 4);
  handle2 = ((void *) object2) + 0x30;
  entry = (void *) (((void *) value) + 0x44);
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
  value->f_78 = 1;
  return gen_callee_811320_0033057c(value->f_4 + 4);
}
