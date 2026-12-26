/* GT PSP EBOOT 0x002a4168 - decode the argument byte stream into an HArray. */
#include "r5u_b12.h"

static void r5u_b12_array_push_002a4168(R5uB12ArraySlot_002a4168 *array_slot, void *block_slot)
{
  R5uB12Array_002a4168 *array;
  u8 *end;
  array = GT_LOAD_P(R5uB12Array_002a4168, array_slot->f_0);
  if (array == 0)
  {
    r5u_b12_callee_00257b7c(r5u_b12_str_004aef98);
  }
  end = GT_LOAD_P(u8, array->f_18);
  if (end == GT_LOAD_P(u8, array->f_1c))
  {
    r5u_b12_callee_0038603c((u8 *)array + 0x14, end, block_slot);
  }
  else
  {
    if (end != 0)
    {
      r5u_b12_callee_00272abc(end, block_slot);
    }
    GT_STORE_P(array->f_18 , end + 4);
  }
}

void *r5u_b12_002a4168(R5uB12ArraySlot_002a4168 *array_slot, GT_PTR32(u8) *text_slot, GT_PTR32(void) *object_slot)
{
  R5uB12BinObj_002a4168 *object;
  R5uB12Array_002a4168 *array;
  u8 *data;
  u8 *end;
  u8 *cursor_data GT_SLOT_INIT;
  u8 *fmt_cursor GT_SLOT_INIT;
  void *block GT_SLOT_INIT;
  u8 alloc_tmp[8];
  s32 ch;
  s32 next_ch;
  s32 token_ch;
  s32 prefix;
  s32 byte_count;
  s32 repeat;
  s32 iterations;
  s32 ch2;
  s32 length;

  r5u_b12_callee_00294a70(array_slot);
  object = (R5uB12BinObj_002a4168 *)GT_LOAD_P(void, *object_slot);
  fmt_cursor = GT_LOAD_P(u8, *text_slot);
  if (object == 0)
  {
    r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
  }
  data = GT_LOAD_FN(GtFn_R5uB12BinVt_002a4168_f_dc, GT_LOAD_P(R5uB12BinVt_002a4168, object->f_0)->f_dc)(object, 0);
  object = (R5uB12BinObj_002a4168 *)GT_LOAD_P(void, *object_slot);
  if (object == 0)
  {
    r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
  }
  length = GT_LOAD_FN(GtFn_R5uB12BinVt_002a4168_f_d8, GT_LOAD_P(R5uB12BinVt_002a4168, object->f_0)->f_d8)(object);
  end = data + length;
  cursor_data = data;
  block = 0;
  byte_count = 0;
  repeat = 0;

  for (;;)
  {
    ch = *fmt_cursor;
    if (ch == 0)
    {
      return array_slot;
    }
    fmt_cursor++;
    if (r5u_b12_isspace(ch))
    {
      do
      {
        ch = *fmt_cursor;
        fmt_cursor++;
      } while (r5u_b12_isspace(ch));
    }
    if (ch == 0)
    {
      return array_slot;
    }
    for (;;)
    {
      prefix = 0;
      next_ch = 0;
      if (ch == 'u' || ch == 'U')
      {
        prefix = ch;
        token_ch = *fmt_cursor;
        if (token_ch != 0)
        {
          fmt_cursor++;
          if (r5u_b12_isspace(token_ch))
          {
            do
            {
              token_ch = *fmt_cursor;
              fmt_cursor++;
            } while (r5u_b12_isspace(token_ch));
          }
        }
      }
      else
      {
        token_ch = ch;
      }
      if (r5u_b12_callee_00377a50(r5u_b12_str_004aeffc, token_ch) == 0)
      {
        next_ch = 0;
        if (prefix != 0 && r5u_b12_isdigit(token_ch))
        {
          byte_count = r5u_b12_parse_number((GT_PTR32(u8) *) &fmt_cursor, token_ch, &next_ch, alloc_tmp);
          if (byte_count == -1)
          {
            next_ch = 0;
          }
          else if (next_ch == '*')
          {
            ch2 = *fmt_cursor;
            if (ch2 == 0)
            {
              goto prefix_consume_all;
            }
            fmt_cursor++;
            if (r5u_b12_isspace(ch2))
            {
              do
              {
                ch2 = *fmt_cursor;
                fmt_cursor++;
              } while (r5u_b12_isspace(ch2));
            }
            if (!r5u_b12_isdigit(ch2))
            {
              goto prefix_consume_all;
            }
            repeat = r5u_b12_parse_number((GT_PTR32(u8) *) &fmt_cursor, ch2, &next_ch, alloc_tmp);
            if (repeat != 0)
            {
              iterations = 0;
              for (;;)
              {
                array = GT_LOAD_P(R5uB12Array_002a4168, array_slot->f_0);
                if (array == 0)
                {
                  r5u_b12_callee_00257b7c(r5u_b12_str_004aef98);
                }
                r5u_b12_callee_002a2cbc(&block, prefix == 'u', (GT_PTR32(u8) *) &cursor_data, end, (u32)byte_count);
                r5u_b12_array_push_002a4168(array_slot, &block);
                iterations++;
                r5u_b12_callee_002579ec(&block);
                if (end <= cursor_data)
                {
                  return array_slot;
                }
                if (repeat <= iterations)
                {
                  break;
                }
              }
              goto label_c28;
            }
          }
          else
          {
            array = GT_LOAD_P(R5uB12Array_002a4168, array_slot->f_0);
            if (array == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004aef98);
            }
            r5u_b12_callee_002a2cbc(&block, prefix == 'u', (GT_PTR32(u8) *) &cursor_data, end, (u32)byte_count);
            r5u_b12_array_push_002a4168(array_slot, &block);
            r5u_b12_callee_002579ec(&block);
          }
        }
        goto end_check;
      }
      else
      {
        ch2 = *fmt_cursor;
        next_ch = 0;
        if (ch2 == 0)
        {
          goto type_single;
        }
        fmt_cursor++;
        if (r5u_b12_isspace(ch2))
        {
          do
          {
            ch2 = *fmt_cursor;
            fmt_cursor++;
          } while (r5u_b12_isspace(ch2));
        }
        next_ch = ch2;
        if (ch2 != '*')
        {
          goto type_single;
        }
        next_ch = 0;
        ch2 = *fmt_cursor;
        if (ch2 == 0)
        {
          goto type_consume_all;
        }
        fmt_cursor++;
        if (r5u_b12_isspace(ch2))
        {
          do
          {
            ch2 = *fmt_cursor;
            fmt_cursor++;
          } while (r5u_b12_isspace(ch2));
        }
        next_ch = ch2;
        if (!r5u_b12_isdigit(ch2))
        {
          goto type_consume_all;
        }
        repeat = r5u_b12_parse_number((GT_PTR32(u8) *) &fmt_cursor, ch2, &next_ch, alloc_tmp);
        if (repeat == 0)
        {
          goto end_check;
        }
        iterations = 0;
        do
        {
          r5u_b12_callee_002a2e38(prefix != 0, token_ch, (GT_PTR32(u8) *) &cursor_data, array_slot);
          iterations++;
          if (end <= cursor_data)
          {
            return array_slot;
          }
        } while (iterations < repeat);
        goto label_c28;
      }
prefix_consume_all:
      for (;;)
      {
        array = GT_LOAD_P(R5uB12Array_002a4168, array_slot->f_0);
        if (array == 0)
        {
          r5u_b12_callee_00257b7c(r5u_b12_str_004aef98);
        }
        r5u_b12_callee_002a2cbc(&block, prefix == 'u', (GT_PTR32(u8) *) &cursor_data, end, (u32)byte_count);
        r5u_b12_array_push_002a4168(array_slot, &block);
        r5u_b12_callee_002579ec(&block);
        if (end <= cursor_data)
        {
          break;
        }
      }
      return array_slot;
type_single:
      r5u_b12_callee_002a2e38(prefix != 0, token_ch, (GT_PTR32(u8) *) &cursor_data, array_slot);
      goto end_check;
type_consume_all:
      do
      {
        r5u_b12_callee_002a2e38(prefix != 0, token_ch, (GT_PTR32(u8) *) &cursor_data, array_slot);
      } while (cursor_data < end);
      return array_slot;
      goto label_c28;
end_check:
      if (end <= cursor_data)
      {
        return array_slot;
      }
      goto inner_next;
label_c28:
inner_next:
      if (next_ch == 0)
      {
        break;
      }
      ch = next_ch;
    }
  }
}
