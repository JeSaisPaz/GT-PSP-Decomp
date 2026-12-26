/* GT PSP EBOOT 0x00062fa8 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00062fa8(void)
{
  *((u32 *) (((void *) GT_LOAD_P(void, gen_ptr_004fbaac)) + 0x18)) = 1;
  return;
}
