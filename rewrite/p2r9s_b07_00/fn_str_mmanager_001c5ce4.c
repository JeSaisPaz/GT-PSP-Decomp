/* GT PSP EBOOT 0x001c5ce4 - leaf helper */
#include "p2r9s_b07_00.h"
u32 fn_str_mmanager_001c5ce4(void *value, Arg1Object_90dabc *object2)
{
  Frame_001c5ce4 frame;
  u8 word;
  s32 *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  GT_PTR32(u8) *call_ptr;
  u32 data_word;
  Vtable_001c5ce4_object2 *object_ptr;
  FUN_002854c8(&frame.slot_1084, frame.slot_1038);
  aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b07_00_001c5ce4_obj1, frame.slot_1084);
  if (GT_LOAD_P(LocalView_p2r9s_b07_00_001c5ce4_obj1, frame.slot_1084) == 0)
  {
    FUN_00257b7c(gen_str_004a2674);
  }
  state = FUN_0028517c(aux_ptr, value, 1);
  if (state != 0)
  {
    FUN_00181f2c(frame.slot_1070, &frame.slot_1084);
    frame.slot_1078 = 0xffffffff;
    GT_STORE_P(frame.slot_1080 , (void *) gen_tbl_004cad90);
    GT_STORE_P(frame.slot_107c , (void *) gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_1074 , (void *) object2);
    ((u32 (*)(void *, void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b07_00_NestedView_001c5ce4_1, frame.slot_1070[0])->voidptr_8))))(frame.slot_1070, &frame.slot_1080);
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_107c) + (-0xc));
    GT_STORE_P(frame.slot_1080 , (void *) gen_tbl_004c9990);
    if ((temp_ptr != gen_arru32_00570fd0) && (FUN_0035c804(GT_LOAD_P(u8, frame.slot_107c) + (-4), 0xffffffff) < 1))
    {
      FUN_0038142c(temp_ptr, frame.slot_108f);
    }
    state = object2->s32_0;
    word = 0;
    data_word = 0;
    if (state != 0)
    {
      if (frame.slot_1044 != '\0')
      {
        FUN_002a06c4(&frame.slot_1080, value);
        FUN_001c5c34(&frame.slot_1088);
        if (frame.slot_1088 == 0)
        {
          FUN_00257b7c(gen_str_004a23a0);
          state = object2->s32_0;
        }
        else
        {
          state = object2->s32_0;
        }
        FUN_001c4680(frame.slot_1088, object2->s32_0, &frame.slot_1080);
        FUN_002579ec(&frame.slot_1088);
        call_ptr = (GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(GT_PTR32(u8), frame.slot_1080)) + (-12));
        if ((call_ptr != gen_arru8ptr_00570fd0) && ((state = FUN_0035c804((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(GT_PTR32(u8), frame.slot_1080)) + (-4)), 0xffffffff), state < 1)))
        {
          FUN_0038142c(call_ptr, &frame.slot_1090);
          word = 1;
          data_word = 1;
          goto label_2;
        }
      }
      word = 1;
      data_word = 1;
    }
    label_2:
    if (GT_LOAD_P(LocalView_p2r9s_b07_00_001c5ce4_obj1, frame.slot_1084) == 0)
    {
      FUN_00257b7c(gen_str_004a2674);
    }
    object_ptr = GT_LOAD_P(Vtable_001c5ce4_object2, GT_LOAD_P(LocalView_p2r9s_b07_00_001c5ce4_obj1, frame.slot_1084)->ptr_0);
    GT_LOAD_FN(Vcall_001c5ce4_1, object_ptr->ptr_11c)(GT_LOAD_P(LocalView_p2r9s_b07_00_001c5ce4_obj1, frame.slot_1084));
    FUN_00181fe4(frame.slot_1070);
    if (word)
      goto label_3;
  }
  thunk_FUN_00257ab8(&frame.slot_108c, gen_arrs32_004f2ed8);
  if (((void *) object2) != (&frame.slot_108c))
  {
    FUN_00257ad8(object2, frame.slot_108c);
  }
  FUN_002579ec(&frame.slot_108c);
  data_word = 0;
  label_3:
  FUN_73c9_002579ec(&frame.slot_1084);

  return data_word;
}
