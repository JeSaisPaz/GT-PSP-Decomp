/* GT PSP EBOOT 0x00091bfc - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00091bfc(GenObj_front_08_arg0_795252 *object)
{
  GenObj_front_08_00091bfc_tmp *entry;
  u32 word;
  gen_callee_e5cf48_00332018(((void *) GT_LOAD_P(GenObj_front_08_00091bfc_tmp, object->f_0)) + 0x20, 0, object->f_4 + (-0x20));
  entry = gen_callee_9ae9ca_00090b60(GT_LOAD_P(GenObj_front_08_00091bfc_tmp, object->f_0));
  entry->f_8 = 0;
  entry->f_c = 0;
  entry->f_10 = 0;
  word = object->f_14;
  entry->f_1c = 0;
  entry->f_14 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  entry->f_18 = 0;
  entry = GT_LOAD_P(GenObj_front_08_00091bfc_tmp, object->f_1c);
  object->f_c = 0x20;
  object->f_8 = 0;
  object->f_10 = 0;
  gen_callee_eab37c_00127440(entry);
  gen_callee_7f729f_00127440(((void *) entry) + 0x20);
  entry->f_40 = 0;
  object->f_18 = 0;
  object->f_24 = 0;
  return;
}
