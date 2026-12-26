/* GT PSP EBOOT 0x00153930 - leaf helper */
#include "p2r9g_b05_00.h"
float p2r9g_p2r9g_b05_00_00153930(Arg0Object_bfc2b0 *value, s32 value2)
{
  float *aux_ptr;
  LocalView_p2r9g_b05_00_00153930_tmp *object_ptr;
  u32 word;
  u32 state;
  float value_f;
  float scale_f;
  if (GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00153930_1, value->ptr_c)->s8_52 == '\b')
  {
    if (value2 == 0)
    {
      value_f = GT_LOAD_P(LocalView_p2r9g_b05_00_00153930_tmp, value->ptr_8)->f32_780;
      scale_f = 1.0f;
      if ((value_f < gen_fdata_004ef414) && ((scale_f = 0.0f, gen_fdata_004ef408 < value_f)))
      {
        aux_ptr = (void *) gen_arrfloat_004ef410;
        object_ptr = (LocalView_p2r9g_b05_00_00153930_tmp *) ((__INTPTR_TYPE__) 2);
        scale_f = gen_data_004ef410;
        while (aux_ptr = (float *) (((u8 *) aux_ptr) + (-4)), (value_f < scale_f) && ((object_ptr = ((void *) object_ptr) + (-1), object_ptr != 0)))
        {
          scale_f = *aux_ptr;
        }

        scale_f = GenAddF(((float *) (void *) gen_arru8_004ef418)[(__UINTPTR_TYPE__) object_ptr], GenMulF(GenSubF(value_f, ((float *) (void *) gen_arru8_004ef408)[(__UINTPTR_TYPE__) object_ptr]), ((float *) (void *) gen_arru8_004ef424)[(__UINTPTR_TYPE__) object_ptr]));
      }
      return scale_f;
    }
    value_f = -1.0f;
    if (value2 == 1)
    {
      return GenMulF(GenSubF(GT_LOAD_P(LocalView_p2r9g_b05_00_00153930_tmp, value->ptr_8)->f32_77c, gen_fdata_004ef404), gen_fdata_004ef400);
    }
  }
  else
  {
    state = (u32) GT_LOAD_P(LocalView_p2r9g_b05_00_NestedView_00153930_1, value->ptr_c)->u8_140f;
    if (state < 9)
    {
      word = 1 << (state & 0x1f);
      object_ptr = (LocalView_p2r9g_b05_00_00153930_tmp *) ((__INTPTR_TYPE__) 1);
      if ((((word & 0x166) == 0) && ((object_ptr = (LocalView_p2r9g_b05_00_00153930_tmp *) ((__INTPTR_TYPE__) 2), (word & 8) == 0))) && ((object_ptr = (LocalView_p2r9g_b05_00_00153930_tmp *) ((__INTPTR_TYPE__) 4), (word & 0x10) == 0)))
      {
        object_ptr = 0;
      }
    }
    else
    {
      object_ptr = 0;
    }
    value_f = -1.0f;
    if (((u32) value2) < ((u32) ((__UINTPTR_TYPE__) object_ptr)))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00153930_tmp, value->ptr_8);
      if (state == 4)
      {
        if (value2 == 1)
        {
          if (0.0f < object_ptr->f32_614)
          {
            return object_ptr->f32_614;
          }
          value_f = 0.0f;
        }
        else
          if (value2 < 2)
        {
          if (value2 == 0)
          {
            if (object_ptr->f32_614 < 0.0f)
            {
              return GenNegF(object_ptr->f32_614);
            }
            value_f = 0.0f;
          }
          else
          {
            value_f = 0.0f;
          }
        }
        else
          if (value2 == 2)
        {
          value_f = object_ptr->f32_610;
          if (object_ptr->f32_614 < 0.0f)
          {
            value_f = GenSubF(value_f, object_ptr->f32_614);
          }
          if (value_f <= 1.0f)
          {
            return value_f;
          }
          value_f = 1.0f;
        }
        else
          if (value2 == 3)
        {
          value_f = object_ptr->f32_610;
          if (0.0f < object_ptr->f32_614)
          {
            value_f = GenAddF(value_f, object_ptr->f32_614);
          }
          if (1.0f < value_f)
          {
            return 1.0f;
          }
        }
        else
        {
          value_f = 0.0f;
        }
      }
      else
      {
        value_f = *((float *) (((u8 *) (((void *) object_ptr) + (value2 * 4))) + 0x610));
      }
    }
  }
  return value_f;
}
