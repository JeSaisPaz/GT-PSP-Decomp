/* GT PSP EBOOT 0x00345688 - classify a category index 0..13 */
#include "r7_geom.h"

u32 geom_category_class_00345688(u32 category)
{
  u32 result;
  result = 2;
  if (category < 0xe)
  {
    result = 0;
    if ((0xc < category) || (((1 << (category & 0x1f)) & 0x1c01U) == 0))
    {
      result = 1;
    }
  }
  return result;
}
