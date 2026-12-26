/* GT PSP EBOOT 0x003aa448 - leaf helper */
#include "g2m_b14.h"
void gen_g2m_b14_003aa448(VtableObject_g2m_b14_004bec30 *object)
{
  Frame_003aa448 frame;
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) ((void *) gen_tbl_004bec30));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bec4c);
  FUN_000a4420(object);
  FUN_003aa078(object->u32_1c, object->u32_20, frame.slot_1f);
  if (object->u32_1c != 0)
  {
    FUN_00331254(object->u32_1c);
  }
  FUN_003a8238(object->u32_10, object->u32_14, &frame.slot_20);
  if (object->u32_10 != 0)
  {
    FUN_00331254(object->u32_10);
  }
  GT_STORE_P(((GT_PTR32(void) *) object)[-1], (void *) ((void *) gen_tbl_004beab0));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bea98);
  return;
}
