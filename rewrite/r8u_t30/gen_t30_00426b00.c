/* GT PSP EBOOT 0x00426b00 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00426b00(GenObj_t30_arg0_2350b9 *object)
{
  GenObj_t30_00426b00_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_t30_00426b00_ptr, object->f_0);
  while (((void *) entry) != object)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    gen_callee_00257c54(entry, 0xc, 4);
    entry = (void *) handle;
  }

  return;
}
