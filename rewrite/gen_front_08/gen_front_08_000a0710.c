/* GT PSP EBOOT 0x000a0710 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_front_08_arg0_addeb4 *gen_front_08_000a0710(GenObj_front_08_arg0_addeb4 *object, s32 value2, s32 value3)
{
  GenObj_front_08_000a0710_tmp *entry;
  GenObj_front_08_arg0_addeb4 *entry2;
  float fvalue;
  float fvalue2;
  object->f_0 = 0.0f;
  object->f_4 = 0.0f;
  object->f_8 = 0.0f;
  object->f_c = 0.0f;
  object->f_10 = 0.0f;
  object->f_14 = 0.0f;
  object->f_18 = 50.0f;
  object->f_1c = 0.0f;
  entry = gen_callee_9800ca_000a66d8(value2 + 0x270);
  if (entry != 0)
  {
    entry2 = ((void *) GT_LOAD_P(GenObj_front_08_arg0_addeb4, entry->f_44)) + (value3 * 0x20);
    fvalue2 = entry2->f_8;
    fvalue = entry2->f_0;
    object->f_4 = GenNegF(entry2->f_4);
    object->f_0 = GenNegF(fvalue);
    object->f_8 = GenNegF(fvalue2);
    fvalue2 = entry2->f_10;
    fvalue = entry2->f_14;
    object->f_c = GenNegF(entry2->f_c) * 0.017453292f;
    object->f_14 = GenNegF(fvalue) * 0.017453292f;
    object->f_10 = GenNegF(fvalue2) * 0.017453292f;
    object->f_18 = entry2->f_18;
    object->f_1c = entry2->f_1c;
  }
  return object;
}
