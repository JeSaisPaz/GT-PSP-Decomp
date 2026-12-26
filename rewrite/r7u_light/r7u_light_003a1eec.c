/* GT PSP EBOOT 0x003a1eec - the pointer at +0x94, or what virtual slot 0x20 returns while it is 0 */
#include "r7u_light.h"

u32 r7u_light_003a1eec(R7uObj_003a1eec_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  if (object->f_94 != 0)
  {
    return (u32) object->f_94;
  }
  return GT_LOAD_FN(R7uFn_003a1eec, *((GT_FNPTR32(R7uFn_003a1eec) *) (GT_LOAD_P(void, object->f_0) + 0x20)))(object, value2, value3, value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10);
}
