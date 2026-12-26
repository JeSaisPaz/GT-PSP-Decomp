/* GT PSP EBOOT 0x00345414 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00345414(void *value, s32 value2)
{
  GenFrame_00345414 frame;
  u32 *handle;
  s32 *handle2;
  s32 result;
  s32 offset;
  u32 word;
  u32 word2;
  s32 *cursor;
  u32 word3;
  GenObj_33_b_00345414_ptr4 *entry;
  GenObj_33_b_00345414_ptr5 *entry2;
  cursor = frame.f_90;
  handle = gen_arru32_00491494;
  handle2 = frame.f_90;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry->f_4;
    word2 = entry->f_8;
    word3 = entry->f_c;
    entry2->f_0 = entry->f_0;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    word = gen_u8_00491504;
    handle = ((void *) entry) + 0x10;
    handle2 = (void *) (&entry2->f_10);
  }
  while ((((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + 0x10) != gen_arru32_00491504);
  entry2->f_14 = entry->f_14;
  entry2->f_10 = word;
  result = gen_callee_00344be4(value);
  offset = 0;
  do
  {
    cursor = cursor + 2;
    if (frame.f_90[0] == (-1))
    {
      label_1:
      gen_callee_00345238(value, result);

      return;
    }
    if (frame.f_90[0] == value2)
    {
      result = frame.f_90[(offset * 2) + 1];
      goto label_1;
    }
    offset = offset + 1;
    if (offset == 0xe)
      goto label_1;
    frame.f_90[0] = *cursor;
  }
  while (1);
}
