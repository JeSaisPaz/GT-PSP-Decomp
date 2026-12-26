/* GT PSP EBOOT 0x003e9e24 - leaf helper */
#include "gen_bulk2_3d_h.h"

u32 gen_3d_h_003e9e24(u32 value, u32 *object2)
{
  u32 word;
  (void) value;
  word = *object2;
  gen_callee_00358094(object2);
  gen_callee2_002579ec(((void *) object2) + 8);
  gen_callee_00257c54(object2, 0xc, 4);
  return word;
}
