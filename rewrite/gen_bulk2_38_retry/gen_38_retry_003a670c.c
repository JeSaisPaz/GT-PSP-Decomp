/* GT PSP EBOOT 0x003a670c - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003a670c(GenObj_38_retry_arg0_635591 *object, u32 *object2, GenObj_38_retry_arg0_635591 *object3)
{
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_38_retry_003a670c_ptr *entry;
  GenObj_38_retry_003a670c_ptr *entry2;
  u32 *handle;
  if (((void *) object2) != object)
  {
    do
    {
      entry = (void *) object3;
      entry2 = (void *) object;
      do
      {
        word = entry->f_4;
        word2 = entry->f_8;
        word3 = entry->f_c;
        entry2->f_0 = entry->f_0;
        entry = ((void *) entry) + 0x10;
        handle = ((void *) entry2) + 0x10;
        entry2->f_4 = word;
        entry2->f_8 = word2;
        entry2->f_c = word3;
        entry2 = (void *) handle;
      }
      while (((void *) entry) != (((void *) object3) + 0xa0));
      *handle = entry->f_0;
      object->f_a8 = object3->f_a8;
      object = ((void *) object) + 0xac;
    }
    while (((void *) object2) != object);
  }
  return;
}
