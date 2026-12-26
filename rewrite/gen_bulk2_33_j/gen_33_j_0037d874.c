/* GT PSP EBOOT 0x0037d874 - leaf helper */
#include "gen_bulk2_33_j.h"

void *gen_33_j_0037d874(GenObj_33_j_arg0_ae2686 *value, void *value2, u32 value3)
{
  u32 state;
  u32 *handle;
  GenObj_33_j_0037d874_ptr2 *entry;
  u32 state2;
  void *handle2;
  if ((value3 & 3) != 0)
  {
    value2 = gen_callee2_0037d378(value, value2, *((u32 *) (((void *) gen_arru32_00493704) + ((value3 & 3) * 4))), 0);
  }
  if ((((s32) value3) >> 2) != 0)
  {
    handle = GT_LOAD_P(void, value->f_48);
    if (handle == 0)
    {
      handle = gen_callee_0037d5fc(value, 0x271);
      GT_STORE_P(value->f_48 , handle);
      *handle = 0;
    }
    state2 = ((s32) value3) >> 3;
    handle2 = value2;
    if (((((s32) value3) >> 2) & 1U) != 0)
      goto label_1;
    while (entry = (void *) handle, state2 != 0)
    {
      while (1)
      {
        handle = GT_LOAD_P(void, entry->f_0);
        if (handle == 0)
        {
          handle = gen_callee_0037d630(value, entry, entry);
          GT_STORE_P(entry->f_0 , handle);
          *handle = 0;
        }
        state = state2 & 1;
        state2 = ((s32) state2) >> 1;
        handle2 = value2;
        if (state == 0)
          break;
        label_1:
        value2 = gen_callee_0037d630(value, handle2, handle);

        gen_callee2_0037e318(value, handle2);
        entry = (void *) handle;
        if (state2 == 0)
          goto label_2;
      }

    }

  }
  label_2:
  return value2;

}
