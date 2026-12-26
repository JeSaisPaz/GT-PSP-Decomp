/* GT PSP EBOOT 0x00444fc4 - leaf helper */
#include "r8u_t21.h"

void r8u_t21_00444fc4(s16 *object, s32 value2_arg, GenObj_t21_arg2_f57cd6 *object3)
{
  s16 word;
  s32 word2;
  s16 value2;
  GenObj_t21_00444fc4_ptr *entry;
  const u8 *base;
  value2 = (s16) value2_arg;
  word2 = object3->f_0;
  entry = GT_LOAD_P(GenObj_t21_00444fc4_ptr, object3->f_4);
  while (1)
  {
    word = object[-1];
    base = (const u8 *) GT_LOAD_P(void, entry->f_0);
    /* A NaN ends the search too: there is no guard before the first entry. */
    if (!(*(const float *) (const void *) (base + value2 * 0xf0 + word2 * 4 + 0x98) < *(const float *) (const void *) (base + word * 0xf0 + word2 * 4 + 0x98)))
      break;
    *object = word;
    object = object + (-1);
  }
  *object = value2;
  return;
}
