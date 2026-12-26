/* GT PSP EBOOT 0x003757f0 - leaf helper */
#include "p2r9g_b13_01.h"
void p2r9g_p2r9g_b13_01_003757f0(Arg0Object_65c68d *object)
{
  Frame_003757f0 frame;
  u8 word;
  u16 value;
  void *aux_ptr;
  s32 state;
  LocalView_p2r9g_b13_01_003757f0_tmp3 *object_ptr;
  value = object->u16_c;
  if ((value & 2) != 0)
  {
    object->s32_14 = 1;
    object->s32_10 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    object->s32_0 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    return;
  }
  if (object->s16_e < 0)
  {
    label_1:
    word = 0;

    object->u16_c = value | 0x800;
  }
  else
  {
    aux_ptr = (void *) FUN_003756c4();
    state = FUN_00374ec8(aux_ptr, (s32) object->s16_e, frame.slot_50);
    if (state < 0)
    {
      value = object->u16_c;
      goto label_1;
    }
    word = (frame.slot_4c & 0xf000) == 0x2000;
    if ((frame.slot_4c & 0xf000) != 0x8000)
    {
      value = object->u16_c;
      label_2:
      object->u16_c = value | 0x800;

      aux_ptr = (void *) FUN_003756c4();
      state = FUN_00331dac(aux_ptr, 0x400);
      goto label_3;
    }
    value = object->u16_c;
    if (((void *) ((GenCode ) GT_LOAD_P(void, object->voidptr_28))) != ((void *) ((__INTPTR_TYPE__) gen_func_00377804)))
      goto label_2;
    object->s32_4c = 0x400;
    object->u16_c = value | 0x400;
  }
  aux_ptr = (void *) FUN_003756c4();
  state = FUN_00331dac(aux_ptr, 0x400);
  label_3:
  if (state == 0)
  {
    object->s32_14 = 1;
    object->u16_c = object->u16_c | 2;
    object->s32_10 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    object->s32_0 = ((s32) ((__INTPTR_TYPE__) object)) + 0x43;
    return;
  }

  object_ptr = (void *) FUN_003756c4();
  value = object->u16_c;
  GT_STORE_P(object_ptr->ptr_3c , (void *) gen_code_003745a4);
  object->u16_c = value | 0x80;
  object->s32_10 = state;
  object->s32_14 = 0x400;
  object->s32_0 = state;
  if (word && ((state = FUN_003739e8((s32) object->s16_e), state != 0)))
  {
    object->u16_c = object->u16_c | 1;
    return;
  }
  return;
}
