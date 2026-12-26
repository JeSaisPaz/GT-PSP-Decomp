/* GT PSP EBOOT 0x00090e24 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090e24(GenObj_front_08_arg0_edbb72 *object)
{
  GenObj_front_08_00090e24_tmp *entry;
  u32 word;
  object->f_c = 0x20;
  object->f_8 = 0;
  entry = gen_callee_58ef51_00090b60(object->f_0);
  word = entry->f_14;
  entry = GT_LOAD_P(GenObj_front_08_00090e24_tmp, object->f_1c);
  object->f_14 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  gen_callee_eab37c_00127440(entry);
  gen_callee_7f729f_00127440(((void *) entry) + 0x20);
  entry->f_40 = 0;
  object->f_18 = 0;
  object->f_24 = 0;
  return;
}
