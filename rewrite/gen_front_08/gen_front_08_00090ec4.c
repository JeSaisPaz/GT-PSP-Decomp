/* GT PSP EBOOT 0x00090ec4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00090ec4(GenObj_front_08_arg0_d8b61e *object)
{
  u32 word;
  GenObj_front_08_00090ec4_tmp2 *entry;
  if (((s8) object->f_18) == '\0')
  {
    entry = GT_LOAD_P(GenObj_front_08_00090ec4_tmp2, object->f_0);
    if (entry != 0)
    {
      if ((object->f_14 == 0) && (0 < object->f_24))
      {
        gen_callee_14c8ca_00090b70(object, object->f_24);
        entry = GT_LOAD_P(GenObj_front_08_00090ec4_tmp2, object->f_0);
        object->f_c = (object->f_2c - object->f_28) + 0x21;
      }
      entry = gen_callee_9ae9ca_00090b60(entry);
      word = object->f_8;
      entry->f_c = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
      word = object->f_c;
      entry->f_8 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
      word = object->f_10;
      entry->f_10 = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
    }
    object->f_18_u8 = 1;
  }
  return;
}
