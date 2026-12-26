/* GT PSP EBOOT 0x0008e0a0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008e0a0(GenObj_front_08_arg0_8c1689 *value)
{
  GenObj_front_08_0008e0a0_tmp *entry;
  u32 word;
  entry = gen_callee_18f30f_0008d290(value);
  word = 0;
  if (entry != 0)
  {
    gen_callee_1cc7ca_0008c788(*((u32 *) (((void *) (((void *) value) + (value->f_74 * 4))) + 0x44)));
    gen_callee_e2c639_0008c554(*((u32 *) (((void *) (((void *) value) + (value->f_74 * 4))) + 0x44)));
    entry = gen_callee_a02d97_0008b548(*((u32 *) (((void *) (((void *) value) + (value->f_74 * 4))) + 0x44)));
    word = entry->f_c;
    word = (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18);
  }
  return word;
}
