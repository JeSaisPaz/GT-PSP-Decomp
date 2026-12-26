/* GT PSP EBOOT 0x003457a0 - leaf helper */
#include "gen_bulk2_33_b.h"

s32 gen_33_b_003457a0(void *value)
{
  s32 state;
  void *handle;
  GenObj_33_b_003457a0_ptr *entry;
  s32 offset;
  offset = 0;
  entry = (void *) gen_arru32_00565528;
  handle = GT_LOAD_P(void, gen_ptr_00565528);
  while (1)
  {
    entry = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + 8;
    state = gen_callee_00331fd8(handle, value);
    if (state == 0)
    {
      return offset;
    }
    offset = offset + 1;
    if (offset == 0xe)
      break;
    handle = GT_LOAD_P(void, entry->f_0);
  }

  return -1;
}
