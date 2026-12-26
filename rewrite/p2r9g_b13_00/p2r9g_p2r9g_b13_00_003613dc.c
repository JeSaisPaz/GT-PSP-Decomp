/* GT PSP EBOOT 0x003613dc - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_003613dc(Arg0Object_6eb385 *value)
{
  s32 *aux_ptr;
  u8 *temp_ptr;
  aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_18);
  while ((aux_ptr != 0) && ((temp_ptr = (void *) FUN_8419_0035c804((s32 *) (((u8 *) aux_ptr) + 12), 0xffffffff), temp_ptr == 0)))
  {
    temp_ptr = (u8 *) ((__INTPTR_TYPE__) (*aux_ptr));
    FUN_00360654(aux_ptr);
    aux_ptr = (void *) temp_ptr;
  }

  value->u32_18 = 0;
  return;
}
