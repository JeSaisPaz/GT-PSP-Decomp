/* GT PSP EBOOT 0x0041283c - leaf helper */
#include "p2r9s_b16_00.h"
void p2r9s_p2r9s_b16_00_0041283c(Arg0Object_ea196e *object, Arg1Object_739dd7 *object2, u32 value3)
{
  s32 state;
  float value_f;
  u32 *aux_ptr;
  float scale_f;
  float ratio_f;
  u8 *object2_bytes = (u8 *) object2;
  while (1)
  {
    aux_ptr = ((void *) object) + (-44);
    state = FUN_00211d54(value3, object2, aux_ptr);
    if (state == 0)
      break;
    object->u32_0 = *aux_ptr;
    object->f32_4 = GenBitsF32((u32) ((u32 *) object)[-10]);
    if (((void *) (&object->f32_8)) != (((void *) object) + (-36)))
    {
      object->f32_14 = GenBitsF32((u32) ((u32 *) object)[-6]);
      object->f32_8 = GenBitsF32((u32) ((u32 *) object)[-9]);
      object->f32_c = GenBitsF32((u32) ((u32 *) object)[-8]);
      object->f32_10 = GenBitsF32((u32) ((u32 *) object)[-7]);
    }
    if (((void *) (&object->f32_18)) == (((void *) object) + (-20)))
    {
      value_f = GenBitsF32((u32) ((u32 *) object)[-1]);
    }
    else
    {
      object->u32_24 = ((u32 *) object)[-2];
      object->f32_18 = GenBitsF32((u32) ((u32 *) object)[-5]);
      object->f32_1c = GenBitsF32((u32) ((u32 *) object)[-4]);
      object->f32_20 = GenBitsF32((u32) ((u32 *) object)[-3]);
      value_f = GenBitsF32((u32) ((u32 *) object)[-1]);
    }
    object->f32_28 = value_f;
    object = (void *) aux_ptr;
  }

  value_f = object2->f32_4;
  object->u32_0 = object2->u32_0;
  object->f32_4 = value_f;
  if (((void *) (&object->f32_8)) != ((Arg1Object_739dd7 *) (object2_bytes + 8)))
  {
    value_f = object2->f32_8;
    ratio_f = object2->f32_c;
    scale_f = object2->f32_10;
    object->f32_14 = object2->f32_14;
    object->f32_8 = value_f;
    object->f32_c = ratio_f;
    object->f32_10 = scale_f;
  }
  if (((void *) (((u8 *) object) + 24)) == ((Arg1Object_739dd7 *) (object2_bytes + 24)))
  {
    value_f = GenBitsF32((u32) object2->u32_28);
  }
  else
  {
    value_f = object2->f32_18;
    ratio_f = GenBitsF32((u32) object2->u32_1c);
    scale_f = GenBitsF32((u32) object2->u32_20);
    object->u32_24 = object2->u32_24;
    object->f32_18 = value_f;
    object->f32_1c = ratio_f;
    object->f32_20 = scale_f;
    value_f = GenBitsF32((u32) object2->u32_28);
  }
  object->f32_28 = value_f;
  return;
}
