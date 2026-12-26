/* GT PSP EBOOT 0x001be554 - leaf helper */
#include "p2r9s_b06_00.h"
s32 p2r9s_p2r9s_b06_00_001be554(Arg0Object_b4a102 *object, u32 value2)
{
  Frame_001be554 frame;
  u32 word;
  s32 value;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  u8 *object_bytes = (u8 *) object;
  state = 0;
  word = object->s32_60;
  if ((word & 0x80000) != 0)
  {
    label_1:
    value = 1;

    if ((word & 0x40000) != 0)
    {
      if (((float) object->f32_c0) == 1.0f)
      {
        frame.slot_34 = (float) object->f32_bc;
        frame.slot_40 = (float) object->f32_b0;
        frame.slot_3c = (float) object->f32_b4;
        frame.slot_38 = (float) object->f32_b8;
      }
      else
      {
        FUN_001af0a8(object->f32_c0, &frame.slot_40, &object->f32_b0);
      }
      value = state;
      if ((((((float) object->f32_d0) != frame.slot_40) || (((float) object->f32_d4) != frame.slot_3c)) || (((float) object->f32_d8) != frame.slot_38)) || (((float) object->f32_dc) != frame.slot_34))
      {
        if ((&object->f32_d0) == (&frame.slot_40))
        {
          state = object->s32_78;
        }
        else
        {
          object->f32_dc = frame.slot_34;
          object->f32_d0 = frame.slot_40;
          object->f32_d4 = frame.slot_3c;
          object->f32_d8 = frame.slot_38;
          state = object->s32_78;
        }
        frame.slot_6c[0] = frame.slot_40;
        frame.slot_78 = frame.slot_34;
        frame.slot_74 = frame.slot_38;
        frame.slot_70 = frame.slot_3c;
        FUN_001669c4(state, frame.slot_6c, &frame.slot_70, &frame.slot_74, &frame.slot_78);
      }
    }
    return value;
  }
  ratio_f = (float) object->f32_cc;
  value_f = (float) FUN_001a4e8c(value2);
  scale_f = 1.0f;
  object->f32_cc = GenAddF(ratio_f, value_f);
  label_2:
  do
  {
    value_f = (float) object->f32_cc;
    while (1)
    {
      while (1)
      {
        while (1)
        {
          while (1)
          {
            while (1)
            {
              if (value_f <= 0.0f)
              {
                object->f32_cc = GenBitsF32((u32) 0);
                if (state == 0)
                {
                  word = object->s32_60;
                  state = 0;
                }
                else
                  if (object->u8_c9 == '\0')
                {
                  word = object->s32_60;
                  state = 1;
                }
                else
                  if (object->u8_cb == '\0')
                {
                  state = 0;
                  GT_LOAD_FN(Vcall_001be554_1, GT_LOAD_P(Vtable_001be554_object, object->ptr_0)->ptr_19c)(object);
                  word = object->s32_60;
                }
                else
                {
                  FUN_0020b16c(object, 0);
                  word = object->s32_60;
                  state = 0;
                }
                goto label_1;
              }
              object->f32_cc = GenSubF(value_f, 0.016666668f);
              if (((s8) object->u8_c8) == '\0')
                break;
              if (object->u8_ca == '\0')
              {
                FUN_001bdf00(object->f32_c4, &object->f32_b0, &object->f32_90);
                FUN_001bdeac(object->f32_c4, &object->f32_c0, &object->f32_a0);
                value_f = (float) object->f32_b0;
              }
              else
              {
                frame.slot_4c = GenSubF((float) object->f32_94, (float) object->f32_84);
                frame.slot_48 = GenSubF((float) object->f32_98, (float) object->f32_88);
                frame.slot_44 = GenSubF((float) object->f32_9c, (float) object->f32_8c);
                frame.slot_50 = GenSubF((float) object->f32_90, (float) object->f32_80);
                FUN_001be024(object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 176), (Arg0Object_b4a102 *) (object_bytes + 144), &frame.slot_50);
                FUN_001bdfdc(GenSubF((float) object->f32_a0, scale_f), object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 192), (Arg0Object_b4a102 *) (object_bytes + 160));
                value_f = (float) object->f32_b0;
              }
              if (value_f == ((float) object->f32_90))
              {
                if (((float) object->f32_b4) == ((float) object->f32_94))
                {
                  if (((float) object->f32_b8) == ((float) object->f32_98))
                  {
                    if (((float) object->f32_bc) == ((float) object->f32_9c))
                    {
                      if (((float) object->f32_c0) == ((float) object->f32_a0))
                      {
                        state = 1;
                        goto label_2;
                      }
                      value_f = (float) object->f32_cc;
                    }
                    else
                    {
                      value_f = (float) object->f32_cc;
                    }
                  }
                  else
                  {
                    value_f = (float) object->f32_cc;
                  }
                }
                else
                {
                  value_f = (float) object->f32_cc;
                }
              }
              else
              {
                value_f = (float) object->f32_cc;
              }
            }

            if (object->u8_ca == '\0')
            {
              FUN_2e56_001bdf00(object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 176), (Arg0Object_b4a102 *) (object_bytes + 128));
              frame.slot_80 = scale_f;
              FUN_4f0e_001bdeac(object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 192), &frame.slot_80);
              value_f = (float) object->f32_b0;
            }
            else
            {
              frame.slot_5c = GenSubF((float) object->f32_84, (float) object->f32_94);
              frame.slot_58 = GenSubF((float) object->f32_88, (float) object->f32_98);
              frame.slot_54 = GenSubF((float) object->f32_8c, (float) object->f32_9c);
              frame.slot_60 = GenSubF((float) object->f32_80, (float) object->f32_90);
              FUN_001be024(object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 176), (Arg0Object_b4a102 *) (object_bytes + 128), &frame.slot_60);
              frame.slot_7c = scale_f;
              FUN_1d06_001bdfdc(GenSubF(scale_f, (float) object->f32_a0), object->f32_c4, (Arg0Object_b4a102 *) (object_bytes + 192), &frame.slot_7c);
              value_f = (float) object->f32_b0;
            }
            if (value_f == ((float) object->f32_80))
              break;
            value_f = (float) object->f32_cc;
          }

          if (((float) object->f32_b4) == ((float) object->f32_84))
            break;
          value_f = (float) object->f32_cc;
        }

        if (((float) object->f32_b8) == ((float) object->f32_88))
          break;
        value_f = (float) object->f32_cc;
      }

      if (((float) object->f32_bc) == ((float) object->f32_8c))
        break;
      value_f = (float) object->f32_cc;
    }

    if (((float) object->f32_c0) == scale_f)
    {
      state = 1;
    }
  }
  while (1);

}
