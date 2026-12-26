/* GT PSP EBOOT 0x0032131c - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_0032131c(Arg0Object_868aa5 *object, Arg1Object_566b0e *value2, Arg1Object_566b0e *value3)
{
  s8 word;
  s8 value;
  s16 data_word;
  u16 field_value;
  u8 raw_word;
  LocalView_p2r9s_b12_00_0032131c_ptr *object_ptr;
  u32 offset;
  u8 *cursor;
  u8 *scan_ptr;
  u32 delta;
  u32 bits;
  u8 *walk_ptr;
  u16 *aux_ptr;
  u8 *offset_ptr;
  u8 *temp_ptr;
  u16 *call_ptr;
  u32 index;
  u32 state;
  u32 code_word;
  s32 distance;
  u8 *data_ptr;
  u32 stride;
  u8 *work_ptr;
  u8 *state_ptr;
  s32 amount;
  word = value2->s8_2;
  value = value3->s8_2;
  bits = object->s32_4;
  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
  offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
  data_word = (s16) object->s32_20;
  field_value = object->u16_22;
  do
  {
    index = (u32) field_value;
    delta = (u32) data_word;
    label_1:
    do
    {
      object_ptr = (void *) (((u8 *) (((void *) value2) + ((bits & ((1 << (((s32) word) & 0x1fU)) - 1U)) * 4))) + 4);
      state = (u32) ((s8) object_ptr->u16_2);
      stride = (u32) object_ptr->u16_0;
      if (0 < ((s32) state))
      {
        offset = (s32) word;
        code_word = state;
        do
        {
          delta = delta - offset;
          bits = bits >> (offset & 0x1f);
          if (((s32) delta) < 0)
          {
            delta = delta + 0x10;
            if (aux_ptr == call_ptr)
            {
              object->s32_4 = bits;
              GT_STORE_P(object->ptr_c , (void *) call_ptr);
              GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
              GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
              object->s16_20 = (s16) delta;
              object->u16_22 = (s16) index;
              GT_STORE_P(object->ptr_8 , (void *) call_ptr);
              GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
              aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              bits = object->s32_4;
              delta = (u32) ((s16) object->s32_20);
              call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
              index = (u32) object->u16_22;
            }
            field_value = *aux_ptr;
            aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
            bits = bits | (((u32) field_value) << (delta & 0x1f));
          }
          object_ptr = (void *) (((u8 *) (((void *) value2) + ((bits & ((1 << (code_word & 0x1f)) - 1U)) * 4))) + (stride * 4));
          state = (u32) ((s8) object_ptr->u16_2);
          stride = (u32) object_ptr->u16_0;
          offset = code_word;
          code_word = state;
        }
        while (0 < ((s32) state));
      }
      delta = delta - object_ptr->u8_3;
      bits = bits >> (object_ptr->u8_3 & 0x1f);
      if (((s32) delta) < 0)
      {
        delta = delta + 0x10;
        if (aux_ptr == call_ptr)
        {
          object->s32_4 = bits;
          GT_STORE_P(object->ptr_c , (void *) call_ptr);
          GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
          GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
          object->s16_20 = (s16) delta;
          object->u16_22 = (s16) index;
          GT_STORE_P(object->ptr_8 , (void *) call_ptr);
          GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
          bits = object->s32_4;
          aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
          call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
          offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
          walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
          temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
          delta = (u32) ((s16) object->s32_20);
          index = (u32) object->u16_22;
        }
        field_value = *aux_ptr;
        aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
        bits = bits | (((u32) field_value) << (delta & 0x1f));
      }
      offset = ~state;
      if (state != 0)
      {
        delta = delta - offset;
        amount = (((1 << (offset & 0x1f)) - 1U) & bits) + stride;
        bits = bits >> (offset & 0x1f);
        if (((s32) delta) < 0)
        {
          delta = delta + 0x10;
          if (call_ptr == aux_ptr)
          {
            object->s32_4 = bits;
            GT_STORE_P(object->ptr_c , (void *) call_ptr);
            GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
            GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
            object->s16_20 = (s16) delta;
            object->u16_22 = (s16) index;
            GT_STORE_P(object->ptr_8 , (void *) call_ptr);
            GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
            bits = object->s32_4;
            aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
            call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
            offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
            walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
            temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
            delta = (u32) ((s16) object->s32_20);
            index = (u32) object->u16_22;
          }
          field_value = *aux_ptr;
          aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
          bits = bits | (((u32) field_value) << (delta & 0x1f));
        }
        if (amount != 0)
        {
          object_ptr = (void *) (((u8 *) (((void *) value3) + 4)) + ((bits & ((1 << (((s32) value) & 0x1fU)) - 1U)) * 4));
          state = (u32) ((s8) object_ptr->u16_2);
          stride = (u32) object_ptr->u16_0;
          if (0 < ((s32) state))
          {
            offset = (s32) value;
            code_word = state;
            do
            {
              delta = delta - offset;
              bits = bits >> (offset & 0x1f);
              if (((s32) delta) < 0)
              {
                delta = delta + 0x10;
                if (call_ptr == aux_ptr)
                {
                  object->s32_4 = bits;
                  GT_STORE_P(object->ptr_c , (void *) call_ptr);
                  GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
                  GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
                  object->s16_20 = (s16) delta;
                  object->u16_22 = (s16) index;
                  GT_STORE_P(object->ptr_8 , (void *) call_ptr);
                  GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
                  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                  bits = object->s32_4;
                  delta = (u32) ((s16) object->s32_20);
                  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                  offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
                  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
                  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
                  index = (u32) object->u16_22;
                }
                field_value = *aux_ptr;
                aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
                bits = bits | (((u32) field_value) << (delta & 0x1f));
              }
              object_ptr = (void *) (((u8 *) (((void *) value3) + (stride * 4))) + ((bits & ((1 << (code_word & 0x1f)) - 1U)) * 4));
              state = (u32) ((s8) object_ptr->u16_2);
              stride = (u32) object_ptr->u16_0;
              offset = code_word;
              code_word = state;
            }
            while (0 < ((s32) state));
          }
          delta = delta - object_ptr->u8_3;
          bits = bits >> (object_ptr->u8_3 & 0x1f);
          if (((s32) delta) < 0)
          {
            delta = delta + 0x10;
            if (call_ptr == aux_ptr)
            {
              object->s32_4 = bits;
              GT_STORE_P(object->ptr_c , (void *) call_ptr);
              GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
              GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
              object->s16_20 = (s16) delta;
              object->u16_22 = (s16) index;
              GT_STORE_P(object->ptr_8 , (void *) call_ptr);
              GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
              bits = object->s32_4;
              aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
              call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
              offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
              walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
              temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
              delta = (u32) ((s16) object->s32_20);
              index = (u32) object->u16_22;
            }
            field_value = *aux_ptr;
            aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
            bits = bits | (((u32) field_value) << (delta & 0x1f));
          }
          offset = ~state;
          if (((s32) state) < 0)
          {
            delta = delta - offset;
            distance = (bits & ((1 << (offset & 0x1f)) - 1U)) + stride;
            bits = bits >> (offset & 0x1f);
            if (((s32) delta) < 0)
            {
              delta = delta + 0x10;
              if (aux_ptr == call_ptr)
              {
                object->s32_4 = bits;
                GT_STORE_P(object->ptr_c , (void *) call_ptr);
                GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
                GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
                object->s16_20 = (s16) delta;
                object->u16_22 = (s16) index;
                GT_STORE_P(object->ptr_8 , (void *) call_ptr);
                GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_8)(object);
                bits = object->s32_4;
                aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
                walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
                temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
                delta = (u32) ((s16) object->s32_20);
                index = (u32) object->u16_22;
              }
              field_value = *aux_ptr;
              aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
              bits = bits | (((u32) field_value) << (delta & 0x1f));
            }
            state = index - distance;
            if (offset_ptr == 0)
            {
              scan_ptr = walk_ptr + (-distance);
              cursor = scan_ptr + amount;
              raw_word = *scan_ptr;
              while (1)
              {
                *walk_ptr = raw_word;
                walk_ptr = walk_ptr + 1;
                scan_ptr = scan_ptr + 1;
                if (temp_ptr == walk_ptr)
                {
                  object->s32_4 = bits;
                  GT_STORE_P(object->ptr_8 , (void *) aux_ptr);
                  GT_STORE_P(object->ptr_c , (void *) call_ptr);
                  GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
                  object->s16_20 = (s16) delta;
                  object->u16_22 = (s16) index;
                  GT_STORE_P(object->ptr_18 , (void *) temp_ptr);
                  GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_c)(object);
                  bits = object->s32_4;
                  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                  offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
                  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
                  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
                  delta = (u32) ((s16) object->s32_20);
                  index = (u32) object->u16_22;
                }
                if (scan_ptr == cursor)
                  break;
                raw_word = *scan_ptr;
              }

            }
            else
            {
              scan_ptr = offset_ptr + index;
              index = (index + amount) & 0x7fff;
              work_ptr = offset_ptr + 0x8000;
              cursor = offset_ptr + (state & 0x7fff);
              state_ptr = offset_ptr + index;
              do
              {
                raw_word = *cursor;
                cursor = cursor + 1;
                data_ptr = scan_ptr + 1;
                *scan_ptr = raw_word;
                *walk_ptr = raw_word;
                walk_ptr = walk_ptr + 1;
                scan_ptr = data_ptr;
                if (work_ptr == data_ptr)
                {
                  scan_ptr = offset_ptr;
                }
                if (work_ptr == cursor)
                {
                  cursor = offset_ptr;
                }
                if (temp_ptr == walk_ptr)
                {
                  object->s32_4 = bits;
                  GT_STORE_P(object->ptr_8 , (void *) aux_ptr);
                  GT_STORE_P(object->ptr_c , (void *) call_ptr);
                  GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
                  object->s16_20 = (s16) delta;
                  object->u16_22 = (s16) index;
                  GT_STORE_P(object->ptr_18 , (void *) temp_ptr);
                  GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_c)(object);
                  bits = object->s32_4;
                  aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
                  call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
                  offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
                  walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
                  temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
                  delta = (u32) ((s16) object->s32_20);
                  index = (u32) object->u16_22;
                }
              }
              while (scan_ptr != state_ptr);
            }
            goto label_1;
          }
        }
        return 0;
      }
      if (0xff < ((s32) stride))
      {
        if (stride == 0x100)
        {
          object->u16_22 = (s16) index;
          object->s32_4 = bits;
          GT_STORE_P(object->ptr_8 , (void *) aux_ptr);
          GT_STORE_P(object->ptr_c , (void *) call_ptr);
          GT_STORE_P(object->ptr_18 , (void *) walk_ptr);
          GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
          object->s16_20 = (s16) delta;
          return 1;
        }
        return 0;
      }
      *walk_ptr = (s8) stride;
      walk_ptr = walk_ptr + 1;
      if (offset_ptr != 0)
      {
        offset_ptr[index] = (s8) stride;
        index = (index + 1) & 0x7fff;
      }
    }
    while (walk_ptr != temp_ptr);

    object->s32_4 = bits;
    GT_STORE_P(object->ptr_8 , (void *) aux_ptr);
    GT_STORE_P(object->ptr_c , (void *) call_ptr);
    GT_STORE_P(object->ptr_1c , (void *) temp_ptr);
    object->s16_20 = (s16) delta;
    object->u16_22 = (s16) index;
    GT_STORE_P(object->ptr_18 , (void *) temp_ptr);
    GT_LOAD_FN(Vcall_0032131c_1, GT_LOAD_P(Vtable_0032131c_object, object->ptr_0)->ptr_c)(object);
    bits = object->s32_4;
    aux_ptr = (void *) GT_LOAD_P(void, object->voidptr_8);
    call_ptr = (void *) GT_LOAD_P(void, object->voidptr_c);
    offset_ptr = (void *) GT_LOAD_P(void, object->voidptr_10);
    walk_ptr = (void *) GT_LOAD_P(void, object->voidptr_18);
    temp_ptr = (void *) GT_LOAD_P(void, object->voidptr_1c);
    data_word = (s16) object->s32_20;
    field_value = object->u16_22;
  }
  while (1);
}
