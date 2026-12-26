/* GT PSP EBOOT 0x00091ac4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00091ac4(GenObj_front_08_arg0_2dca5a *object, s32 value2, s32 value3)
{
  GenObj_front_08_00091ac4_ptr *entry;
  GenObj_front_08_00091ac4_tmp *entry2;
  entry2 = GT_LOAD_P(GenObj_front_08_00091ac4_tmp, object->f_1c);
  object->f_4 = value3;
  object->f_0 = value2;
  object->f_8 = 0;
  object->f_c = 0;
  gen_callee_eab37c_00127440(entry2);
  gen_callee_7f729f_00127440(((void *) entry2) + 0x20);
  entry2->f_40 = 0;
  object->f_24 = 0;
  object->f_18 = 0;
  entry = gen_callee_58ef51_00090b60(object->f_0);
  entry->f_1c = 0;
  entry->f_0 = 0x4c504e4d;
  entry->f_4 = 0x64000000;
  entry->f_8 = 0;
  entry->f_c = 0;
  entry->f_10 = 0;
  entry->f_18 = 0;
  object->f_28 = value2 + 0x20;
  object->f_2c = value2 + 0x20;
  object->f_34 = 0;
  object->f_30 = 0;
  return;
}
