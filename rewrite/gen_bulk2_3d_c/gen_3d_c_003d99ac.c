/* GT PSP EBOOT 0x003d99ac - fill a count of two-byte entries with a template pair */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003d99ac(GenObj_3d_c_arg0_1cc627 *destination, s32 count, GenObj_3d_c_arg0_1cc627 *template_entry)
{
  s32 index = 0;
  if (count != 0)
  {
    do
    {
      index = index + 1;
      if (destination != 0)
      {
        destination->f_0 = template_entry->f_0;
        destination->f_1 = template_entry->f_1;
      }
      destination = destination + 1;
    }
    while (count != index);
  }
  return;
}
