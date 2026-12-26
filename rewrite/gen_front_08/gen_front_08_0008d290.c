/* GT PSP EBOOT 0x0008d290 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008d290(GenObj_front_08_arg0_572969 *value)
{
  u32 word;
  word = 1;
  if ((value->f_6c != '\x01') || ((*((s32 *) (((void *) (((void *) value) + (value->f_74 * 4))) + 0x50))) == 0x481907ff))
  {
    word = 0;
  }
  return word;
}
