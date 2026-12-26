/* GT PSP EBOOT 0x002d0f8c - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 *gen_2c_a_002d0f8c(u32 value, u32 value2)
{
  u32 state;
  u32 *handle;
  state = gen_callee_0031ca54(gen_arru8_0053c580, value2, 0xffffffff);
  handle = 0;
  if (state < 2)
  {
    *((u32 *) (void *) ((u8 *) gen_arru32_0053c588 + (state * 8))) = value;
    *((u32 *) (void *) ((u8 *) gen_arru32_0053c58c + (state * 8))) = state;
    handle = (void *) ((u8 *) gen_arru32_0053c588 + (state * 8));
  }
  return handle;
}
