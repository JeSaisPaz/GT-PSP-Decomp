/* GT PSP EBOOT 0x00427458 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00427458(GenObj_t30_arg0_763357 *object)
{
  GenFrame_00427458 frame;
  GenObj_t30_00427458_ptr *entry;
  s32 offset;
  s32 *handle;
  entry = GT_LOAD_P(GenObj_t30_00427458_ptr, object->f_0);
  while (((void *) entry) != object)
  {
    handle = GT_LOAD_P(void, entry->f_0);
    gen_callee_00426a40(entry->f_c, entry->f_10, frame.f_30);
    offset = entry->f_c;
    if (offset != 0)
    {
      gen_callee2_00257c54(offset, ((entry->f_14 - offset) >> 2) << 2, 4);
    }
    gen_callee_00265d68(((void *) entry) + 8);
    gen_callee_00257c54(entry, 0x18, 4);
    entry = (void *) handle;
  }

  return;
}
