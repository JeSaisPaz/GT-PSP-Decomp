/* GT PSP EBOOT 0x003ece8c - copy 0x24-byte records from a source range into a destination range */
#include "gen_bulk2_3d_i.h"

void *gen_3d_i_003ece8c(GenObj_3d_i_arg2_d84765 *source_record, u32 *end_raw, GenObj_3d_i_arg2_d84765 *destination_record)
{
  GenObj_3d_i_arg2_d84765 *source = source_record;
  GenObj_3d_i_arg2_d84765 *destination = destination_record;
  GenObj_3d_i_arg2_d84765 *end = (void *)end_raw;

  if (source != end)
  {
    do
    {
      if (destination != 0)
      {
        *destination = *source;
      }
      source = source + 1;
      destination = destination + 1;
    }
    while (source != end);
  }
  return destination;
}
