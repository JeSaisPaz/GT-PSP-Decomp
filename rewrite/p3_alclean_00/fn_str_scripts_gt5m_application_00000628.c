/* GT PSP EBOOT 0x00000628 - leaf helper */
#include "p3_alclean_00.h"
u32 fn_str_scripts_gt5m_application_00000628(u32 value, u32 value2)
{
  Frame_00000628 frame;
  Vtable_00000628_tmp *object_ptr;
  LocalView_p3_alclean_00_00000628_ptr *item_ptr;
  frame.slot_20[0] = value;
  FUN_003188d4(frame.slot_30);
  FUN_000016f8(frame.slot_20, value2);
  FUN_00001444(gen_str_00493744);
  FUN_000016a4();
  FUN_003188fc(frame.slot_30);
  if (GT_LOAD_P(void, gen_ptr_00570f40) != 0)
  {
    object_ptr = (Vtable_00000628_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00570f40))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00570f40);
    while (1)
    {
      GT_LOAD_FN(Vcall_00000628_1, object_ptr->ptr_8)();
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_00000628_ptr, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
    }

  }
  return 0;
}
