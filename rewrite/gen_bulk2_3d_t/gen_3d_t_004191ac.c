/* GT PSP EBOOT 0x004191ac - leaf helper */
#include "gen_bulk2_3d_t.h"

GenObj_3d_t_004191ac_tmp4 *gen_3d_t_004191ac(GenObj_3d_t_arg0_b0936b *value, u32 *object2)
{
  void *handle;
  GenObj_3d_t_004191ac_tmp2 *entry;
  void *handle2;
  GenObj_3d_t_004191ac_tmp4 *entry2;
  handle2 = ((void *) value) + 4;
  entry2 = handle2;
  if (GT_LOAD_P(GenObj_3d_t_004191ac_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_3d_t_004191ac_tmp2, value->f_8);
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
  if (entry2 == handle2)
  {
    entry2 = handle2;
  }
  else
    if ((*object2) < entry2->f_10)
  {
    entry2 = handle2;
  }
  return entry2;
}
