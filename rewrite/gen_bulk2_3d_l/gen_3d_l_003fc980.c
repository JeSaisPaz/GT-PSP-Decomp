/* GT PSP EBOOT 0x003fc980 - leaf helper */
#include "gen_bulk2_3d_l.h"

void gen_3d_l_003fc980(GenObj_3d_l_arg0_c9bee8 *object)
{
  GenObj_3d_l_003fc980_ptr *entry;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_3d_l_003fc980_ptr, object->f_0);
  while (((void *) entry) != object)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    gen_callee_00257c54(entry, 0xc, 4);
    entry = (void *) handle;
  }

  return;
}
