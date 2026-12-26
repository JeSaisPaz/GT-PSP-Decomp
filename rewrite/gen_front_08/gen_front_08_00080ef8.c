/* GT PSP EBOOT 0x00080ef8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00080ef8(GenObj_front_08_arg0_2cc433 *value)
{
  GenFrame_00080ef8 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  s16 offset;
  s32 state;
  u8 *handle;
  GenObj_front_08_00080ef8_ptr2 *entry;
  GenObj_front_08_00080ef8_ptr3 *entry2;
  entry = GT_LOAD_P(GenObj_front_08_00080ef8_ptr2, value->f_48);
  value->f_7a_u16 = 0;
  if (entry != 0)
  {
    entry2 = (void *) frame.f_1c;
    frame.f_1c[0] = gen_data_00485a14;
    handle = GT_LOAD_P(void, gen_ptr_00485a10);
    if (GT_LOAD_P(void, gen_ptr_00485a10) != 0)
    {
      while (1)
      {
        state = GT_LOAD_FN(GenVfn_00080ef8_1, GT_LOAD_P(GenVt_00080ef8_ptr2, entry->f_0)->f_30)(entry, handle);
        if ((-1) < state)
        {
          offset = ((u16) value->f_7a);
          *((s16 *) (((void *) (((void *) value) + (offset * 2))) + 0x7c)) = (s16) state;
          value->f_7a = offset + 1;
        }
        handle = GT_LOAD_P(void, entry2->f_0);
        entry2 = ((void *) entry2) + 4;
        if (handle == 0)
          break;
        entry = GT_LOAD_P(GenObj_front_08_00080ef8_ptr2, value->f_48);
      }

    }
  }
  return;
}
