/* GT PSP EBOOT 0x00354a74 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00354a74(s8 value)
{
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value == '\0') | 0xe7000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
