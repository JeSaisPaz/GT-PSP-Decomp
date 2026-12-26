/* GT PSP EBOOT 0x004427dc - leaf helper */
#include "r8u_t21.h"

void r8u_t21_004427dc(GenObj_t21_arg0_b293d0 *object, u32 *object2)
{
  GenFrame_004427dc frame;
  u32 word;
  u32 word2;
  u32 word3;
  u32 *handle;
  GenObj_t21_arg0_b293d0 *entry;
  entry = (void *) frame.f_40;
  if (((void *) object) == object2)
  {
    gen_callee_004424bc(frame.f_40, object2);
    do
    {
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      object->f_0 = entry->f_0;
      entry = ((void *) entry) + 0x10;
      handle = ((void *) object) + 0x10;
      object->f_4 = word;
      object->f_8 = word2;
      object->f_c = word3;
      object = (void *) handle;
    }
    while (((void *) entry) != frame.f_20);
    *handle = entry->f_0;
  }
  else
  {
    gen_callee2_004424bc(object, object2);
  }
  return;
}
