/* GT PSP EBOOT 0x003f1adc - leaf helper */
#include "gen_bulk2_3d_j.h"

void gen_3d_j_003f1adc(GenObj_3d_j_arg0_9e95dd *object)
{
  GenObj_3d_j_003f1adc_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_3d_j_003f1adc_ptr, object->f_0);
  while (((void *) entry) != object)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    gen_callee_00257c54(entry, 0xc, 4);
    entry = (void *) handle;
  }

  return;
}
