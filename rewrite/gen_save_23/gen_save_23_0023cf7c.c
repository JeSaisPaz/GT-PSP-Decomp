/* GT PSP EBOOT 0x0023cf7c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_0023cf7c(s32 value, void *object2)
{
  s32 state;
  state = gen_callee_de734e_0041784c(value + 0x2c, object2);
  return (u8) ((value + 0x30) != state);
}
