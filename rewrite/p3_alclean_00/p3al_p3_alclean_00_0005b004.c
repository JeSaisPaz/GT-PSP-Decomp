/* GT PSP EBOOT 0x0005b004 - leaf helper */
#include "p3_alclean_00.h"
void *p3al_p3_alclean_00_0005b004(Arg0Object_a4fd16 *object, u32 value2)
{
  (void) value2;
  if (GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005b004_1, object->ptr_0)->s32_5ac == 0)
  {
    return GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005b004_1, object->ptr_0);
  }
  return 0;
}
