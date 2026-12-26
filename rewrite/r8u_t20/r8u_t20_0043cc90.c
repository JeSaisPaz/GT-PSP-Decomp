/* GT PSP EBOOT 0x0043cc90 - leaf helper */
#include "r8u_t20.h"

GenObj_t20_0043cc90_ptr *r8u_t20_0043cc90(void *value, s32 value2, u32 value3)
{
  GenFrame_0043cc90 frame;
  GenObj_t20_0043cc90_ptr *entry;
  s32 state;
  u32 *handle;
  handle = value + (value2 * 8);
  if (((value == 0) || ((frame.f_20[0] = value3, entry = gen_callee_0043cc04(value, handle, frame.f_20), ((void *) handle) == entry))) || ((state = gen_callee_00331fd8(GT_LOAD_P(void, entry->f_0), frame.f_20[0]), state != 0)))
  {
    entry = 0;
  }
  return entry;
}
