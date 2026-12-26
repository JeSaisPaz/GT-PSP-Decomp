/* GT PSP EBOOT 0x00343bb4 - first halfword plus 0x1c */
#include "r7_engine.h"

s32 engine_record_half_plus_1c_00343bb4(u16 *record)
{
  return record[0] + 0x1c;
}
