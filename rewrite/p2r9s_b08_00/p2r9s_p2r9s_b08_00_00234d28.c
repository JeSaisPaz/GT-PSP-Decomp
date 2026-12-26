/* GT PSP EBOOT 0x00234d28 - leaf helper */
#include "p2r9s_b08_00.h"
void p2r9s_p2r9s_b08_00_00234d28(float fvalue, Arg1Object_7a075d *value2)
{
  LocalView_p2r9s_b08_00_00234d28_tmp *object_ptr;
  u8 *aux_ptr;
  void *cursor;
  void *temp_ptr;
  s32 state;
  s32 offset;
  void *call_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  u64 result;
  u64 call_result;
  s32 status;
  value_f = value2->f32_14;
  scale_f = value_f;
  if (value_f <= fvalue)
  {
    scale_f = fvalue;
  }
  ratio_f = value2->f32_18;
  if (scale_f < value2->f32_18)
  {
    ratio_f = scale_f;
  }
  value2->f32_20 = ratio_f;
  if (ratio_f < value2->f32_2c)
  {
    value2->f32_2c = ratio_f;
    value_f = value2->f32_14;
  }
  if ((ratio_f == value_f) || (value2->f32_30 == 0.0f))
  {
    value2->f32_30 = ratio_f;
    result = sceKernelGetSystemTimeWide_0032a05c();
    value2->u64_38 = result;
    result = sceKernelGetSystemTimeWide_0032a05c();
    value2->u64_48 = result;
    cursor = 0;
    value2->f32_40 = GenBitsF32((u32) 0xbf800000);
    object_ptr = (void *) value2;
    do
    {
      cursor = cursor + 1;
      object_ptr->u32_50 = 0;
      object_ptr = ((void *) object_ptr) + 4;
    }
    while (cursor != ((void *) ((__INTPTR_TYPE__) 0x20)));
    value2->u32_d0 = 0;
  }
  else
  {
    result = sceKernelGetSystemTimeWide_0032a05c();
    cursor = (void *) ((__INTPTR_TYPE__) ((s32) (((u64) result) >> 0x20)));
    aux_ptr = (u8 *) ((__INTPTR_TYPE__) ((u32) result));
    temp_ptr = aux_ptr - value2->s32_38;
    status = FUN_fix705a50_0036b518(temp_ptr, ((s32) (((s32) ((__INTPTR_TYPE__) cursor)) - value2->s32_3c)) - ((u32) (((void *) aux_ptr) < temp_ptr)), 1000, 0);
    if (status < 0xfb)
    {
      object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_48);
    }
    else
    {
      offset = value2->s32_d0;
      state = offset + 1;
      value2->s32_d0 = state;
      *((float *) (((u8 *) (((void *) value2) + (offset * 4))) + 0x50)) = GenDivF(GenMulF(GenSubF(ratio_f, value2->f32_30), 1000.0f), gt_fpu_cvt_s_w(status));
      if (0x1f < state)
      {
        value2->u32_d0 = 0;
      }
      value2->f32_30 = ratio_f;
      call_result = sceKernelGetSystemTimeWide_0032a05c();
      value2->u64_38 = call_result;
      object_ptr = (void *) GT_LOAD_P(void, value2->voidptr_48);
    }
    temp_ptr = (void *) ((__INTPTR_TYPE__) ((u32) (((void *) aux_ptr) < ((void *) ((__INTPTR_TYPE__) (aux_ptr - ((u8 *) object_ptr)))))));
    call_ptr = ((u8 *) cursor) - value2->s32_4c;
    if ((0 < (((u8 *) call_ptr) - ((u8 *) temp_ptr))) || ((call_ptr == temp_ptr) && (900000 < (aux_ptr - ((u8 *) object_ptr)))))
    {
      scale_f = 0.0f;
      value2->u64_48 = result;
      cursor = 0;
      offset = 0;
      value_f = value2->f32_50;
      object_ptr = (void *) value2;
      while (1)
      {
        offset = offset + 1;
        if (0.0f < value_f)
        {
          scale_f = GenAddF(scale_f, value_f);
          cursor = cursor + 1;
        }
        if (offset == 0x20)
          break;
        value_f = object_ptr->f32_54;
        object_ptr = ((void *) object_ptr) + 4;
      }

      if ((0.0f < GenDivF(scale_f, (float) ((__INTPTR_TYPE__) cursor))) && (4 < ((u32) ((__UINTPTR_TYPE__) cursor))))
      {
        scale_f = GenDivF(GenSubF(value2->f32_18, value2->f32_20), GenDivF(scale_f, (float) ((__INTPTR_TYPE__) cursor)));
        if ((value2->f32_40 <= 0.0f) || (scale_f < value2->f32_40))
        {
          value2->f32_40 = scale_f;
        }
      }
    }
  }
  return;
}
