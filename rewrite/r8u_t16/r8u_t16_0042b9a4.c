/* GT PSP EBOOT 0x0042b9a4 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_0042b9a4(GenObj_t16_arg0_9beb2b *object)
{
  GenObj_t16_0042b9a4_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_t16_0042b9a4_ptr, object->f_0);
  while (((void *) entry) != object)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    gen_callee_00331254(entry, 0xc, 4);
    entry = (void *) handle;
  }

  return;
}
