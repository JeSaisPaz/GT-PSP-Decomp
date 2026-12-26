/* GT PSP EBOOT 0x003423d4 - scan eight records for an entry matching a query key */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_003423d4(s32 base, u32 query_key)
{
  s32 status;
  s32 index;
  s32 cursor;

  cursor = base + 0x489c;
  for (index = 0; index < 8; index++)
  {
    status = (s32)gen_callee_0033b964((u32)cursor, (s32)query_key);
    cursor = cursor + 0x16;
    if (status != 0)
    {
      return 1;
    }
  }
  return 0;
}
