/* GT PSP EBOOT 0x00345634 - leaf helper */
#include "p2r9g_b13_00.h"
s8 *fn_str_undefined_00345634(u32 value)
{
  s8 *aux_ptr;
  aux_ptr = (void *) gen_str_004b174c;
  if (value < 0xe)
  {
    aux_ptr = (s8 *) ((__INTPTR_TYPE__) ((u32) GenLoadLE(gen_arru8_00565528, value * 8, 4)));
  }
  return aux_ptr;
}
