/* GT PSP EBOOT 0x003cec94 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003cec94(Arg0Object_5d3dec *object, void *value2)
{
  value2 = ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (u32) (__UINTPTR_TYPE__) value2));
  if (object->s32_0 == 0)
  {
    return;
  }
  GT_STORE_P(object->ptr_0 , (void *) value2);
  FUN_0010415c(value2);
  return;
}
