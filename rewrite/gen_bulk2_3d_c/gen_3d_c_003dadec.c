/* GT PSP EBOOT 0x003dadec - copy seven-word record bodies with nested payload copies */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dadec(u32 *first, u32 *end, u32 *template_words)
{
  s32 *record = (s32 *)(void *)first;
  s32 *source = (s32 *)(void *)template_words;
  s32 *end_record = (void *)end;
  if (record != end_record)
  {
    do
    {
      *record = *source;
      gen_callee_003d9fdc(record + 1, source + 1);
      gen_callee_003dac3c(record + 4, source + 4);
      record = record + 7;
    }
    while (record != end_record);
  }
  return;
}
