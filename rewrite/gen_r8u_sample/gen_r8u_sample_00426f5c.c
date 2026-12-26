/* GT PSP EBOOT 0x00426f5c - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r8u_sample_00426f5c(GenObj_r8u_sample_arg0_f560e0 *object)
{
  u32 *handle;
  GenObj_r8u_sample_00426f5c_ptr3 *entry;
  GenObj_r8u_sample_00426f5c_ptr3 *entry2;
  entry2 = GT_LOAD_P(GenObj_r8u_sample_00426f5c_ptr3, object->f_0);
  if (((void *) entry2) != object)
  {
    handle = GT_LOAD_P(void, entry2->f_0);
    while (1)
    {
      entry = (void *) handle;
      gen_callee_002579ec(((void *) entry2) + 8);
      gen_callee_00257c54(entry2, 0xc, 4);
      if (((void *) object) == entry)
        break;
      handle = GT_LOAD_P(void, entry->f_0);
      entry2 = entry;
    }

  }
  return;
}
