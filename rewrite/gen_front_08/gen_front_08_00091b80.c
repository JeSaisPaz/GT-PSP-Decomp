/* GT PSP EBOOT 0x00091b80 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00091b80(GenObj_front_08_arg0_14faaa *object, s32 value2, s32 value3)
{
  GenObj_front_08_00091b80_tmp *entry;
  entry = GT_LOAD_P(GenObj_front_08_00091b80_tmp, object->f_1c);
  object->f_4 = value3;
  object->f_0 = value2;
  object->f_8 = 0;
  object->f_c = 0;
  gen_callee_eab37c_00127440(entry);
  gen_callee_7f729f_00127440(((void *) entry) + 0x20);
  entry->f_40 = 0;
  object->f_24 = 0;
  object->f_18 = 0;
  object->f_28 = value2 + 0x20;
  object->f_2c = value2 + 0x20;
  object->f_34 = 0;
  object->f_30 = 0;
  return;
}
