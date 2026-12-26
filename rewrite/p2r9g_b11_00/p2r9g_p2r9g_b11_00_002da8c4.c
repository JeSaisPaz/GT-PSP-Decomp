/* GT PSP EBOOT 0x002da8c4 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002da8c4(float fvalue)
{
  s16 state;
  s32 offset;
  FnPtr_002da8c4_ptr status;
  s8 delta;
  u32 word;
  LocalView_p2r9g_b11_00_002da8c4_tmp3 *object_ptr;
  LocalView_p2r9g_b11_00_002da8c4_ptr2 *item_ptr;
  s32 buffer[4];
  u8 *buffer_bytes = (u8 *) buffer;
  FUN_002e7808();
  offset = (s32) ((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer_bytes);
  item_ptr = (LocalView_p2r9g_b11_00_002da8c4_ptr2 *) (buffer_bytes + offset);
  offset = FUN_656a_002da268(buffer_bytes + offset);
  FUN_002e782c();
  if (0 < offset)
  {
    do
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da8c4_tmp3, item_ptr->ptr_0);
      if ((object_ptr->u8_8f & 1) != 0)
      {
        status = (FnPtr_002da8c4_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_002da8c4_ptr, GT_LOAD_P(Vtable_002da8c4_obj1, ((LocalView_p2r9g_b11_00_002da8c4_obj1 *) (((void *) object_ptr) + 0x90))->ptr_0)->ptr_c));
        if (status == 0)
        {
          word = object_ptr->u32_c;
        }
        else
        {
          (*status)(fvalue, object_ptr);
          word = object_ptr->u32_c;
        }
        if ((word & 0x100) == 0)
        {
          state = object_ptr->s16_ea;
        }
        else
        {
          object_ptr->f32_f0 = GenBitsF32((u32) 0);
          object_ptr->s32_ec = object_ptr->s32_ec + 1;
          state = object_ptr->s16_ea;
        }
        if (((-1) < state) && (object_ptr->s32_ec < (*((s32 *) (((state * 0x100) + GT_LOAD_P(void, gen_ptr_0053c698)) + 0xec)))))
        {
          object_ptr->f32_f0 = GenAddF(object_ptr->f32_f0, fvalue);
        }
        if ((word & 0x10) == 0)
        {
          delta = object_ptr->s8_e9;
          label_1:
          if (delta < '\x01')
          {
            object_ptr->u32_fc = 0;
          }
          else
            if (object_ptr->f32_34 <= object_ptr->f32_30)
          {
            if ('\x01' < delta)
              goto label_2;
            object_ptr->s8_e9 = delta + '\x01';
            object_ptr->u32_fc = 0;
          }
          else
          {
            object_ptr->u32_fc = 0;
          }

          object_ptr->u16_70 = 0;
          object_ptr->u8_8e = 0;
        }
        else
        {
          if ((object_ptr->u8_11 & 1) != 0)
          {
            delta = object_ptr->s8_e9;
            goto label_1;
          }
          label_2:
          FUN_014b_002da0e4(object_ptr, 0);

        }
      }
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + 4;
    }
    while (offset != 0);
  }
  return;
}
