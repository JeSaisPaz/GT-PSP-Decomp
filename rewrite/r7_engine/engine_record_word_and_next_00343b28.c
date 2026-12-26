/* GT PSP EBOOT 0x00343b28 - read first halfword and advance record by 12 bytes */
#include "r7_engine.h"

u16 *engine_record_word_and_next_00343b28(u16 *record, u32 *out)
{
  if (out != 0)
    *out = record[0];
  return record + 12;
}
