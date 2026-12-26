/* GT PSP EBOOT 0x002ffc78 - leaf helper */
#include "p2r6_b11_01.h"
void p2r6_p2r6_b11_01_002ffc78(Arg0Object_a8e097 *object, u32 value2)
{
  u16 word;
  LocalView_p2r6_b11_01_002ffc78_tmp *object_ptr;
  LocalView_p2r6_b11_01_002ffc78_tmp2 *item_ptr;
  object_ptr = FUN_002ffbb4(object, value2);
  if ((object_ptr->u16_e2 & 0x4000) == 0)
  {
    word = object_ptr->u16_e2;
  }
  else
  {
    item_ptr = (object_ptr->s16_ea * 6) + GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r6_b11_01_002ffc78_tmp2, object->ptr_0)->voidptr_7c);
    item_ptr->u16_2 = item_ptr->u16_2 & 0xbfff;
    word = object_ptr->u16_e2;
  }
  object_ptr->u16_e2 = word & 0xfffb;
  return;
}
