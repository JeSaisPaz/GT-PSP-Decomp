/* GT PSP EBOOT 0x003d7970 - leaf helper */
#include "gen_bulk2_3d_a.h"

void gen_3d_a_003d7970(void *value, void *value2)
{
  void *handle;
  if (((s32) (((void *) value2) - ((void *) value))) < 0x88)
  {
    gen_callee_003d78a0(value, (u32 *) value2);
    return;
  }
  handle = ((void *) value) + 0x80;
  gen_callee2_003d78a0(value, handle);
  for (; value2 != handle; handle = ((void *) handle) + 8)
  {
    /* The 8-byte element travels by value in a2:a3; a1 is unused. */
    gen_callee_003d752c(handle, 0, ((u32 *) handle)[0], ((u32 *) handle)[1]);
  }

  return;
}
