/* GT PSP EBOOT 0x00431220 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00431220(GenObj_t30_arg0_c98eff *object)
{
  u32 *handle;
  GenObj_t30_00431220_ptr3 *entry;
  GenObj_t30_00431220_ptr3 *entry2;
  entry2 = GT_LOAD_P(GenObj_t30_00431220_ptr3, object->f_0);
  if (((void *) entry2) != object)
  {
    handle = GT_LOAD_P(void, entry2->f_0);
    while (1)
    {
      entry = (void *) handle;
      gen_callee3_002579ec(((void *) entry2) + 8);
      gen_callee_00257c54(entry2, 0xc, 4);
      if (((void *) entry) == object)
        break;
      handle = GT_LOAD_P(void, entry->f_0);
      entry2 = entry;
    }

  }
  return;
}
