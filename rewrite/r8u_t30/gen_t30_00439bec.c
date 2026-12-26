/* GT PSP EBOOT 0x00439bec - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00439bec(GenObj_t30_arg0_705642 *value, GenObj_t30_arg1_5bf83c *value2)
{
  s16 state;
  s16 word;
  if (value2->f_a == 0)
  {
    word = ((s16) (((s32) (((void *) value2) - ((void *) (((void *) value) + 0xc)))) >> 2)) * 0x7bdf;
    state = value->f_6;
    value2->f_a_u16 = 1;
    value2->f_e = state;
    if ((-1) < state)
    {
      *((s16 *) (((void *) (((void *) value) + (state * 0x7c))) + 0x18)) = word;
    }
    value->f_6 = word;
  }
  return;
}
