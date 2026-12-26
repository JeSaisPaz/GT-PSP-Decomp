/* GT PSP EBOOT 0x00439d14 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00439d14(GenObj_t30_arg0_705642 *value, GenObj_t30_arg1_495595 *value2)
{
  s16 word;
  s16 word2;
  s32 state;
  s32 state2;
  if (value2->f_a != 0)
  {
    word = value2->f_c;
    state2 = (s32) word;
    word2 = value2->f_e;
    state = (s32) word2;
    value2->f_a_u16 = 0;
    value2->f_c_u16 = 0xffff;
    value2->f_e_u16 = 0xffff;
    if (state2 < 0)
    {
      value->f_6 = word2;
    }
    else
    {
      *((s16 *) (((void *) (((void *) value) + (state2 * 0x7c))) + 0x1a)) = word2;
    }
    if ((-1) < state)
    {
      *((s16 *) (((void *) (((void *) value) + (state * 0x7c))) + 0x18)) = word;
    }
    if ((-1) < state2)
    {
      return ((void *) (((void *) value) + (state2 * 0x7c))) + 0xc;
    }
    if ((-1) < state)
    {
      return ((void *) (((void *) value) + (state * 0x7c))) + 0xc;
    }
  }
  return 0;
}
