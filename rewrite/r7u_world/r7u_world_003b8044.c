/* GT PSP EBOOT 0x003b8044 - leaf helper */
#include "r7u_world.h"

u8 *r7u_world_003b8044(s32 value)
{
  return GT_LOAD_P(void, (&r7u_ptr_004dd248)[value]);
}
