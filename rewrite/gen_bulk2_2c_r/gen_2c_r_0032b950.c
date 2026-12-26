/* GT PSP EBOOT 0x0032b950 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032b950(s32 value, u32 *object2)
{
  u32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_r_0032b950_ptr2 *entry;
  u32 *handle2;
  GenObj_2c_r_0032b950_ptr4 *entry2;
  handle = gen_callee_0032b948(value, *object2);
  if (handle == 0)
  {
    return;
  }
  gen_callee2_003304e0(value + 0x8fc);
  handle2 = object2;
  do
  {
    entry2 = (void *) handle;
    entry = (void *) handle2;
    word = entry->f_4;
    word2 = entry->f_8;
    word3 = entry->f_c;
    entry2->f_0 = entry->f_0;
    handle2 = ((void *) entry) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    handle = &entry2->f_10;
  }
  while (handle2 != (((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object2)))))))))))) + 416));
  word = *handle2;
  entry2->f_14 = entry->f_14;
  entry2->f_10 = word;
  gen_callee2_0033057c(value + 0x8fc);
  return;
}
