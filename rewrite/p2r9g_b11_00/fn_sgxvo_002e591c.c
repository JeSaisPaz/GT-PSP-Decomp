/* GT PSP EBOOT 0x002e591c - leaf helper */
#include "p2r9g_b11_00.h"
s32 fn_sgxvo_002e591c(Arg0Object_c58012 *object, s32 value2, s32 value3, s32 value4, s32 value5)
{
  u8 word;
  u8 value;
  LocalView_p2r9g_b11_00_002e591c_tmp *object_ptr;
  LocalView_p2r9g_b11_00_002e591c_ptr *item_ptr;
  void *aux_ptr;
  void *cursor;
  void *scan_ptr;
  s32 data_word;
  void *walk_ptr;
  s32 offset;
  u8 *gen_ptr_0053ca3c_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_0053ca3c);
  if (value5 < 1)
  {
    value5 = 1;
  }
  scan_ptr = (void *) GT_LOAD_P(void, object->voidptr_0);
  data_word = object->s32_4;
  if (value4 == 1)
  {
    object_ptr = (LocalView_p2r9g_b11_00_002e591c_tmp *) ((__INTPTR_TYPE__) (-1));
    cursor = (void *) ((__INTPTR_TYPE__) (-1));
    walk_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    offset = 0;
    if (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))))
    {
      item_ptr = (void *) (gen_ptr_0053ca3c_bytes + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x38));
      do
      {
        if (((item_ptr->u8_4 & 1) != 0) && (item_ptr->s32_8 == value3))
        {
          aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_6));
          if (((s32) (((u32) value2))) < ((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))))
          {
            if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
            {
              aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
              label_1:
              object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);

              cursor = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_6));
              walk_ptr = aux_ptr;
            }
            else
            {
              if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) aux_ptr))
              {
                aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
                goto label_1;
              }
              if (cursor == aux_ptr)
              {
                aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
                if (((s32) (__INTPTR_TYPE__) aux_ptr) < ((s32) (__INTPTR_TYPE__) walk_ptr))
                {
                  offset = offset + 1;
                  goto label_2;
                }
                goto label_1;
              }
            }
            offset = offset + 1;
          }
          else
          {
            offset = offset + 1;
          }
        }
        label_2:
        scan_ptr = scan_ptr + 1;

        item_ptr = ((void *) item_ptr) + 0x38;
      }
      while (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))));
    }
    label_3:
    if (value5 <= offset)
    {
      return (s32) ((__INTPTR_TYPE__) object_ptr);
    }

    label_4:
    scan_ptr = (void *) FUN_002e5798(object, value2);

  }
  else
  {
    if (value4 < 2)
    {
      if (value4 == 0)
      {
        object_ptr = (LocalView_p2r9g_b11_00_002e591c_tmp *) ((__INTPTR_TYPE__) (-1));
        cursor = (void *) ((__INTPTR_TYPE__) (-1));
        walk_ptr = (void *) ((__INTPTR_TYPE__) (-1));
        offset = 0;
        if (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))))
        {
          item_ptr = (void *) (gen_ptr_0053ca3c_bytes + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x38));
          do
          {
            if (((item_ptr->u8_4 & 1) != 0) && (item_ptr->s32_8 == value3))
            {
              aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_6));
              if (((s32) (((u32) ((__UINTPTR_TYPE__) aux_ptr)))) < ((s32) (((u32) value2))))
              {
                offset = offset + 1;
              }
              else
              {
                if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
                {
                  aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
                  label_5:
                  object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);

                  cursor = (void *) ((__INTPTR_TYPE__) ((s32) item_ptr->s16_6));
                  walk_ptr = aux_ptr;
                }
                else
                {
                  if (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) aux_ptr))
                  {
                    aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
                    goto label_5;
                  }
                  if (cursor == aux_ptr)
                  {
                    aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_c);
                    if (((s32) (__INTPTR_TYPE__) aux_ptr) < ((s32) (__INTPTR_TYPE__) walk_ptr))
                    {
                      offset = offset + 1;
                      goto label_6;
                    }
                    goto label_5;
                  }
                }
                offset = offset + 1;
              }
            }
            label_6:
            scan_ptr = scan_ptr + 1;

            item_ptr = ((void *) item_ptr) + 0x38;
          }
          while (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))));
        }
        goto label_3;
      }
    }
    else
      if (value4 == 2)
    {
      offset = 0;
      walk_ptr = 0;
      if (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))))
      {
        object_ptr = (LocalView_p2r9g_b11_00_002e591c_tmp *) (gen_ptr_0053ca3c_bytes + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x38));
        value = object_ptr->u8_4;
        cursor = scan_ptr;
        while (1)
        {
          cursor = cursor + 1;
          if (((value & 1) != 0) && (object_ptr->s32_8 == value3))
          {
            offset = offset + 1;
            walk_ptr = walk_ptr + ((u32) (value2 <= object_ptr->s16_6));
          }
          if (((s32) (((u32) data_word))) < ((s32) (((u32) ((__UINTPTR_TYPE__) cursor)))))
            break;
          value = object_ptr->u8_3c;
          object_ptr = ((void *) object_ptr) + 0x38;
        }

      }
      if (value5 <= offset)
      {
        if (((s32) (((u32) ((__UINTPTR_TYPE__) walk_ptr)))) < 1)
        {
          return -1;
        }
        object_ptr = (void *) FUN_e85b_002d5e2c();
        if (walk_ptr == 0)
        {
          GenTrap();
        }
        cursor = 0;
        if (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) <= ((s32) (((u32) data_word))))
        {
          item_ptr = (void *) (gen_ptr_0053ca3c_bytes + (((s32) ((__INTPTR_TYPE__) scan_ptr)) * 0x38));
          value = item_ptr->u8_4;
          while (1)
          {
            scan_ptr = scan_ptr + 1;
            if (((((value & 1) != 0) && (item_ptr->s32_8 == value3)) && (value2 <= item_ptr->s16_6)) && ((word = GenSrem((s32) ((__INTPTR_TYPE__) object_ptr), (s32) ((__INTPTR_TYPE__) walk_ptr)) == ((u32) ((__UINTPTR_TYPE__) cursor)), cursor = cursor + 1, word)))
            {
              return item_ptr->s32_0;
            }
            if (((s32) (((u32) data_word))) < ((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))))
              break;
            value = item_ptr->u8_3c;
            item_ptr = ((void *) item_ptr) + 0x38;
          }

        }
        if ((gen_data_004dbb3c & 1) == 0)
        {
          return -1;
        }
        fn_str_s_s_d_s_0ca6_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048dab4, 0x1bf, gen_str_0048db00, offset, cursor, GenSrem((s32) ((__INTPTR_TYPE__) object_ptr), (s32) ((__INTPTR_TYPE__) walk_ptr)));
        return -1;
      }
      goto label_4;
    }
    if ((gen_data_004dbb3c & 1) == 0)
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    }
    else
    {
      fn_str_s_s_d_s_9c4c_002d43b8(GT_LOAD_P(void, gen_ptr_004dbb40), gen_str_0048dab4, 0x1cb, gen_str_0048dae4, value4);
      scan_ptr = (void *) ((__INTPTR_TYPE__) (-1));
    }
  }
  return (s32) ((__INTPTR_TYPE__) scan_ptr);
}
