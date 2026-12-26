/* GT PSP EBOOT 0x00345858 - store value below 14 */
#include "r7_geom.h"

u32 geom_level_store_below_14_00345858(u32 * out, u32 value)
{
  if (value < 0xe)
  {
    *out = value;
  }
  return (u8) (value < 0xe);
}
