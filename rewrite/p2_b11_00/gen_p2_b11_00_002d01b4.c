/* GT PSP EBOOT 0x002d01b4 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002d01b4(float fvalue, Arg1Object_ae32e3 *object2)
{
  u8 word;
  s32 state;
  u16 *aux_ptr;
  LocalView_p2_b11_00_002d01b4_ptr2 *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = GT_LOAD_P(LocalView_p2_b11_00_002d01b4_ptr2, object2->ptr_64);
  if ((object_ptr == 0) || ((state = FUN_f5f9_00316844(), state != 0)))
  {
    GT_LOAD_FN(Vcall_002d01b4_1, GT_LOAD_P(Vtable_002d01b4_object2, object2->ptr_0)->ptr_0)(object2);
    return;
  }
  scale_f = (float) object2->f32_70;
  ratio_f = 0.0f;
  object2->f32_70 = GenAddF(scale_f, fvalue);
  value_f = GenDivF((float) ((u16) object_ptr->u16_2), 100.0f);
  if (value_f != 0.0f)
  {
    ratio_f = GenDivF(GenAddF(scale_f, fvalue), value_f);
  }
  word = 1.0f <= ratio_f;
  if (word)
  {
    ratio_f = 1.0f;
  }
  switch (object_ptr->u16_0)
  {
    case 1:
      object2->u32_68 = (u32) ((u16) object_ptr->u16_2);
      goto label_1;

    case 2:
      object2->f32_6c = ratio_f;
      break;

    case 3:
      object2->f32_6c = GenBitsF32((u32) 0x3f800000);
      break;

    case 4:
      object2->f32_6c = GenSubF(1.0f, ratio_f);
      break;

    case 5:
      object2->f32_6c = GenBitsF32((u32) 0);

  }

  if (word)
  {
    label_1:
    object2->f32_70 = GenBitsF32((u32) 0);

    aux_ptr = &object_ptr->u16_4;
    if (object_ptr->u16_4 == 0)
    {
      aux_ptr = 0;
    }
    GT_STORE_P(object2->ptr_64 , (void *) aux_ptr);
  }
  return;
}
