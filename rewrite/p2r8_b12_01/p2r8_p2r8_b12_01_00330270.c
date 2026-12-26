/* GT PSP EBOOT 0x00330270 - leaf helper */
#include "p2r8_b12_01.h"
u32 p2r8_p2r8_b12_01_00330270(u32 value, s32 value2)
{
  Frame_00330270 frame;
  LocalView_p2r8_b12_01_00330270_tmp *object_ptr;
  LocalView_p2r8_b12_01_00330270_ptr *item_ptr;
  (void) value;
  if (value2 == 1)
  {
    thunk_FUN_00330d24(frame.slot_20);
    FUN_00330d40(frame.slot_20);
    gen_data_004dcda0 = gen_data_00565270 + 1;
    gen_data_00565270 = gen_data_004dcda0;
    FUN_1eba_00330d80(frame.slot_20);
    FUN_00330da0(frame.slot_20);
  }
  else
    if ((value2 == 2) || (value2 < 0))
  {
    FUN_00330228();
  }
  if (GT_LOAD_P(void, gen_ptr_00573404) != 0)
  {
    object_ptr = (LocalView_p2r8_b12_01_00330270_tmp *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, gen_ptr_00573404))[1]);
    item_ptr = GT_LOAD_P(void, gen_ptr_00573404);
    while (1)
    {
      if (GT_LOAD_FN(Vcall_00330270_1, object_ptr->ptr_8) != 0)
      {
        GT_LOAD_FN(Vcall_00330270_1, object_ptr->ptr_8)(value2, object_ptr->u32_c);
      }
      item_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_00330270_ptr, item_ptr->ptr_0);
      if (item_ptr == 0)
        break;
      object_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_00330270_tmp, item_ptr->ptr_4);
    }

  }
  return 0;
}
