/* GT PSP EBOOT 0x00427010 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_t30_00427010(GenObj_t30_arg0_493869 *value, u32 *object2)
{
  void *handle;
  GenObj_t30_00427010_tmp2 *entry;
  void *handle2;
  GenObj_t30_00427010_tmp4 *entry2;
  handle2 = ((void *) value) + 4;
  entry2 = handle2;
  if (GT_LOAD_P(GenObj_t30_00427010_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_t30_00427010_tmp2, value->f_8);
    do
    {
      if (entry->f_10 < (*object2))
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        handle = GT_LOAD_P(void, entry->f_8);
        entry2 = (void *) entry;
      }
      entry = handle;
    }
    while (handle != 0);
  }
  if ((entry2 != handle2) && (entry2->f_10 <= (*object2)))
  {
    handle2 = entry2;
  }
  return handle2;
}
