/* GT PSP EBOOT 0x00440434 - leaf helper */
#include "r8u_t20.h"

u32 r8u_t20_00440434(GenObj_t20_arg0_f80ec8 *value, u32 value2, u32 value3, GenObj_t20_arg3_82677e *value4, u32 value5)
{
  GenFrame_00440434 frame;
  s8 state;
  GenObj_t20_00440434_tmp *entry;
  if (value3 < value->f_10)
  {
    entry = (void *) ((u8 *) GT_LOAD_P(GenObj_t20_00440434_tmp, value->f_30) + (value3 * 0x30));
    frame.f_30[0] = entry->f_18;
    if (frame.f_30[0] != 0)
    {
      if (value4 == 0)
      {
        value4 = GT_LOAD_P(GenObj_t20_arg3_82677e, value->f_68);
      }
      state = entry->f_13;
      if ((state != '\0') && ((value4->f_28 & 1) == 0))
      {
        if ((value4->f_28 & 2) == 0)
        {
          entry = gen_callee_003503b4((u8) state, GT_LOAD_P(GenObj_t20_00440434_tmp, entry->f_14));
          if (entry == 0)
          {
            return 0;
          }
        }
        else
        {
          entry = gen_callee_003502ac((u8) state, GT_LOAD_P(GenObj_t20_00440434_tmp, entry->f_14));
          if (entry == 0)
          {
            return 0;
          }
        }
      }
      do
      {
        entry = gen_callee_0043f7f8(value, value2, value3, value4, frame.f_30, value5);
      }
      while (entry != 0);
      return 1;
    }
  }
  return 0;
}
