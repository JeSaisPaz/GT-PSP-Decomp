/* GT PSP EBOOT 0x0043be50 - leaf helper */
#include "r8u_t19.h"

GenObj_t19_0043be50_ptr *r8u_t19_0043be50(void *value, s32 value2, u32 value3)
{
  GenFrame_0043be50 frame;
  GenObj_t19_0043be50_ptr *entry;
  s32 state;
  u32 *handle;
  handle = value + (value2 * 8);
  if (((value == 0) || ((frame.f_20[0] = value3, entry = gen_callee_0043bdc4(value, handle, frame.f_20), ((void *) handle) == entry))) || ((state = gen_callee_00331fd8(GT_LOAD_P(void, entry->f_0), frame.f_20[0]), state != 0)))
  {
    entry = 0;
  }
  return entry;
}
