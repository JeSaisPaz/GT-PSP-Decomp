/* GT PSP EBOOT 0x003510a8 - leaf helper */
#include "p2r5_b13_00.h"
u32 *p2r5_p2r5_b13_00_003510a8(u32 value)
{
  u32 *aux_ptr;
  aux_ptr = (void *) (((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((value >> 0x18) << 0x10) | 0x10000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (value & 0xffffff) | 0xa000000;
  GT_STORE_P(gen_ptr_00568e5c , (GT_PTR32(void) *) aux_ptr);
  return aux_ptr;
}
