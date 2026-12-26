/* GT PSP EBOOT 0x0005ebf8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005ebf8(GenObj_front_04_arg0_e631f5 *object)
{
  s32 state;
  GenObj_front_04_0005ebf8_tmp2 *entry;
  u32 word;
  state = gen_callee_5f2072_0005ea90(object);
  if (state != 0)
  {
    entry = gen_callee_69c9fe_0008d5d4(((void *) GT_LOAD_P(GenObj_front_04_0005ebf8_tmp2, object->f_0)) + 0x3f80);
    word = entry->f_e0;
    gen_callee_06a6cb_000d6dac(GT_LOAD_P(GenObj_front_04_0005ebf8_tmp2, object->f_0)->f_5ac, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
  }
  return (u8) (state != 0);
}
