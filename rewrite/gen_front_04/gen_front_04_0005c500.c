/* GT PSP EBOOT 0x0005c500 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005c500(GenObj_front_04_arg0_22b27d *object, u32 value2, u32 value3_word, u32 value4_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  GenObj_front_04_0005c500_tmp *entry;
  u32 result;
  u32 status;
  entry = GT_LOAD_P(GenObj_front_04_0005c500_tmp, object->f_0);
  entry->f_3fdb = 1;
  result = entry->f_5ac;
  gen_callee_c82339_0005c080(GT_LOAD_P(GenObj_front_04_0005c500_tmp, object->f_0), value4);
  status = gen_callee_3d5748_000d3dfc(result, value2, value3, ((void *) GT_LOAD_P(GenObj_front_04_0005c500_tmp, object->f_0)) + 0x3e7c);
  GT_LOAD_P(GenObj_front_04_0005c500_tmp, object->f_0)->f_3fdb = 0;
  return status;
}
