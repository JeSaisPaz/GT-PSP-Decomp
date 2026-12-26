/* GT PSP EBOOT 0x002fda9c - leaf helper */
#include "p2r9g_b11_01.h"
LocalView_p2r9g_b11_01_002fda9c_tmp *p2r9g_p2r9g_b11_01_002fda9c(Arg0Object_e853f9 *object, s32 value2, u32 value3)
{
  LocalView_p2r9g_b11_01_002fda9c_tmp *object_ptr;
  LocalView_p2r9g_b11_01_002fda9c_tmp2 *item_ptr;
  s32 state;
  state = FUN_91ce_002fd804(object, value2, value3);
  object_ptr = gt_ptr_from_u32((u32) state);
  if (state == 0)
  {
    object_ptr = (void *) FUN_002fd934(object, value2, value3);
    if (object_ptr != 0)
    {
      item_ptr = (LocalView_p2r9g_b11_01_002fda9c_tmp2 *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fda9c_tmp2, object->ptr_0)) + (value2 * 0xf0));
      object_ptr->u16_6 = item_ptr->u16_ec;
      item_ptr->s16_ec = (s16) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - object->s32_44)) >> 3)));
    }
  }
  return object_ptr;
}
