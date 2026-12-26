/* GT PSP EBOOT 0x00155c9c - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_00155c9c(GenObj_r3_rows_arg0_a62b14 *object, GenObj_r3_rows_arg1_570bc0 *object2, s32 value3)
{
  GenObj_r3_rows_00155c9c_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  GenObj_r3_rows_arg1_570bc0 *entry2;
  GenObj_r3_rows_arg1_570bc0 *entry3;
  s32 *handle;
  if ((object2->f_0 + 1U) < 2)
  {
    return;
  }
  entry = gen_callee2_00155180(object->f_0, (u8) GT_LOAD_P(GenObj_r3_rows_00155c9c_ptr, object->f_8)->f_0);
  if (entry->f_4 == object2->f_0)
  {
    return;
  }
  entry->f_70 = entry->f_38;
  entry2 = (void *) (&entry->f_4);
  entry3 = (void *) (&entry->f_3c);
  do
  {
    offset = entry2->f_4;
    offset2 = entry2->f_8;
    offset3 = entry2->f_c;
    entry3->f_0 = entry2->f_0;
    entry2 = ((void *) entry2) + 0x10;
    handle = ((void *) entry3) + 0x10;
    entry3->f_4 = offset;
    entry3->f_8 = offset2;
    entry3->f_c = offset3;
    entry3 = (void *) handle;
  }
  while (entry2 != (((void *) entry) + 0x34));
  *handle = entry2->f_0;
  entry3 = ((void *) object2) + 0x30;
  entry->f_38 = value3;
  entry2 = (void *) (((void *) entry) + 1);
  do
  {
    offset = object2->f_4;
    offset2 = object2->f_8;
    offset3 = object2->f_c;
    entry2->f_0 = object2->f_0;
    object2 = ((GenObj_r3_rows_arg1_570bc0 *) ((void *) object2 + 0x10));
    handle = (void *) (((void *) entry2) + 4);
    entry2->f_4 = offset;
    entry2->f_8 = offset2;
    entry2->f_c = offset3;
    entry2 = (void *) handle;
  }
  while (object2 != entry3);
  *handle = object2->f_0;
  if (entry->f_0 == (-1))
  {
    entry->f_0 = value3;
  }
  offset = entry->f_a0;
  if (offset == 0)
  {
    return;
  }
  if (offset == 3)
  {
    return;
  }
  if (offset == 1)
  {
    entry->f_a0 = 2;
    return;
  }
  offset2 = entry->f_4;
  offset = entry->f_38;
  if (offset2 < entry->f_3c)
  {
    offset3 = entry->f_70;
    if (0 < offset)
    {
      if (offset3 < 1)
      {
        offset = offset - offset3;
        goto label_1;
      }
      if (offset2 < 1)
      {
        offset = offset - offset3;
        goto label_1;
      }
      if (entry->f_3c < 1)
      {
        offset = offset - offset3;
        goto label_1;
      }
      entry->f_a8 = entry->f_a8 + 1;
    }
  }
  else
  {
    offset3 = entry->f_70;
  }
  offset = offset - offset3;
  label_1:
  if (offset < 0)
  {
    offset = 0;
  }

  entry->f_ac = entry->f_ac + offset;
  if (entry->f_b0 < offset)
  {
    entry->f_b0 = offset;
  }
  value3 = value3 - offset2;
  if (599 < offset)
  {
    entry->f_b4 = entry->f_b4 + 1;
  }
  if (value3 < 0)
  {
    value3 = 0;
  }
  entry->f_b8 = value3 + entry->f_b8;
  if (entry->f_bc < value3)
  {
    entry->f_bc = value3;
  }
  if (value3 < 0x5dc)
  {
    offset = entry->f_a4;
  }
  else
  {
    entry->f_c0 = entry->f_c0 + 1;
    offset = entry->f_a4;
  }
  if (offset != 0)
  {
    offset2 = entry->f_cc;
    entry->f_c4 = entry->f_c4 + offset2;
    if (entry->f_c8 < offset2)
    {
      entry->f_c8 = offset2;
    }
    if (0x707 < offset2)
    {
      entry->f_d0 = entry->f_d0 + 1;
    }
  }
  entry->f_a4 = offset + 1;
  entry->f_cc = value3;
  return;
}
