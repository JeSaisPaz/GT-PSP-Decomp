/* GT PSP EBOOT 0x003d98d8 - copy two-byte entries across a source range */
#include "gen_bulk2_3d_c.h"

GenObj_3d_c_arg2_1cc627 *gen_3d_c_003d98d8(GenObj_3d_c_arg2_1cc627 *source, u8 *end_raw, GenObj_3d_c_arg2_1cc627 *destination)
{
  GenObj_3d_c_arg2_1cc627 *end = (void *)end_raw;
  while (source != end)
  {
    if (destination != 0)
    {
      destination->f_0 = source->f_0;
      destination->f_1 = source->f_1;
    }
    source = source + 1;
    destination = destination + 1;
  }
  return destination;
}
