/* GT PSP EBOOT 0x002a3464 - format an argument list into the output string slot. */
#include "r5u_b12.h"

void *r5u_b12_002a3464(void *out_slot, GT_PTR32(u8) *text_slot, GT_PTR32(void) *object_slot)
{
  R5uB12FmtObj_002a3464 *object;
  R5uB12FmtObj_002a3464 *arg_object;
  u8 *cursor GT_SLOT_INIT;
  u8 *out_text GT_SLOT_INIT;
  u8 alloc_tmp[8];
  void *arg_obj GT_SLOT_INIT;
  s32 ch;
  s32 token_ch;
  s32 next_ch;
  s32 prefix;
  s32 count;
  s32 repeat;
  s32 iterations;
  s32 saved_index;
  u32 arg_count;
  u32 index;

  out_text = r5u_b12_data_00570fdc;
  cursor = GT_LOAD_P(u8, *text_slot);
  object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
  if (object == 0)
  {
    r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
  }
  index = 0;
  arg_count = GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_7c, GT_LOAD_P(R5uB12FmtVt_002a3464, object->f_0)->f_7c)(object);
  count = 0;
  repeat = 0;
  arg_obj = 0;
  while ((ch = *cursor) != 0)
  {
    cursor++;
    if (r5u_b12_isspace(ch))
    {
      do
      {
        ch = *cursor;
        cursor++;
      } while (r5u_b12_isspace(ch));
    }
    if (ch == 0)
    {
      break;
    }
    do
    {
      prefix = 0;
      token_ch = ch;
      if (ch == 'u' || ch == 'U')
      {
        prefix = ch;
        token_ch = *cursor;
        if (token_ch != 0)
        {
          cursor++;
          if (r5u_b12_isspace(token_ch))
          {
            do
            {
              token_ch = *cursor;
              cursor++;
            } while (r5u_b12_isspace(token_ch));
          }
        }
      }
      if (r5u_b12_callee_00377a50(r5u_b12_str_004aeffc, token_ch) == 0)
      {
        next_ch = 0;
        if (prefix != 0)
        {
          count = -1;
          next_ch = token_ch;
          if (r5u_b12_isdigit(token_ch))
          {
            count = r5u_b12_parse_number((GT_PTR32(u8) *) &cursor, token_ch, &next_ch, alloc_tmp);
          }
          if (next_ch == '*')
          {
            s32 saved;
            ch = *cursor;
            saved = 0;
            if (ch != 0)
            {
              cursor++;
              if (r5u_b12_isspace(ch))
              {
                do
                {
                  ch = *cursor;
                  cursor++;
                } while (r5u_b12_isspace(ch));
              }
              saved = ch;
              if (r5u_b12_isdigit(ch))
              {
                repeat = r5u_b12_parse_number((GT_PTR32(u8) *) &cursor, ch, &next_ch, alloc_tmp);
                if (repeat != 0)
                {
                  iterations = 0;
                  arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
                  saved_index = (s32)index;
                  for (;;)
                  {
                    index = (u32)saved_index + 1;
                    iterations++;
                    if (arg_object == 0)
                    {
                      r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
                    }
                    GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, (u32)saved_index);
                    r5u_b12_callee_002a31cc(prefix == 'u', &arg_obj, count, &out_text);
                    r5u_b12_callee_002579ec(&arg_obj);
                    if (arg_count <= index || repeat <= iterations)
                    {
                      break;
                    }
                    arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
                    saved_index = (s32)index;
                  }
                }
                goto token_done;
              }
            }
            next_ch = saved;
            arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
            saved_index = (s32)index;
            for (;;)
            {
              index = (u32)saved_index + 1;
              if (arg_object == 0)
              {
                r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
              }
              GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, (u32)saved_index);
              r5u_b12_callee_002a31cc(prefix == 'u', &arg_obj, count, &out_text);
              r5u_b12_callee_002579ec(&arg_obj);
              if (arg_count <= index)
              {
                break;
              }
              arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
              saved_index = (s32)index;
            }
            goto token_done;
          }
          arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
          if (arg_object == 0)
          {
            r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
          }
          GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, index);
          r5u_b12_callee_002a31cc(prefix == 'u', &arg_obj, count, &out_text);
          index = index + 1;
          r5u_b12_callee_002579ec(&arg_obj);
        }
      }
      else
      {
        next_ch = 0;
        ch = *cursor;
        if (ch == 0)
        {
          next_ch = 0;
        }
        else
        {
          cursor++;
          if (r5u_b12_isspace(ch))
          {
            do
            {
              ch = *cursor;
              cursor++;
            } while (r5u_b12_isspace(ch));
          }
          if (ch == '*')
          {
            s32 saved;
            next_ch = 0;
            ch = *cursor;
            saved = 0;
            if (ch != 0)
            {
              cursor++;
              if (r5u_b12_isspace(ch))
              {
                do
                {
                  ch = *cursor;
                  cursor++;
                } while (r5u_b12_isspace(ch));
              }
              saved = ch;
              next_ch = saved;
              if (r5u_b12_isdigit(ch))
              {
                repeat = r5u_b12_parse_number((GT_PTR32(u8) *) &cursor, ch, &next_ch, alloc_tmp);
                if (repeat != 0)
                {
                  iterations = 0;
                  arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
                  saved_index = (s32)index;
                  for (;;)
                  {
                    index = (u32)saved_index + 1;
                    iterations++;
                    if (arg_object == 0)
                    {
                      r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
                    }
                    GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, (u32)saved_index);
                    r5u_b12_callee_002a32cc(token_ch, &arg_obj, &out_text);
                    r5u_b12_callee_002579ec(&arg_obj);
                    if (arg_count <= index || repeat <= iterations)
                    {
                      break;
                    }
                    arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
                    saved_index = (s32)index;
                  }
                }
                goto token_done;
              }
            }
            next_ch = saved;
            arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
            saved_index = (s32)index;
            for (;;)
            {
              index = (u32)saved_index + 1;
              if (arg_object == 0)
              {
                r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
              }
              GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, (u32)saved_index);
              r5u_b12_callee_002a32cc(token_ch, &arg_obj, &out_text);
              r5u_b12_callee_002579ec(&arg_obj);
              if (arg_count <= index)
              {
                break;
              }
              arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
              saved_index = (s32)index;
            }
            goto token_done;
          }
          next_ch = ch;
        }
        if (ch != '*')
        {
          arg_object = (R5uB12FmtObj_002a3464 *)GT_LOAD_P(void, *object_slot);
          if (arg_object == 0)
          {
            r5u_b12_callee_00257b7c(r5u_b12_str_004aef34);
          }
          GT_LOAD_FN(GtFn_R5uB12FmtVt_002a3464_f_84, GT_LOAD_P(R5uB12FmtVt_002a3464, arg_object->f_0)->f_84)(&arg_obj, arg_object, index);
          r5u_b12_callee_002a32cc(token_ch, &arg_obj, &out_text);
          index = index + 1;
          r5u_b12_callee_002579ec(&arg_obj);
        }
      }
token_done:
      ch = next_ch;
    } while (ch != 0);
  }
  r5u_b12_callee_002910d0(out_slot, out_text, r5u_b12_string_rep(out_text)->length, 0x10);
  r5u_b12_release_string(out_text, alloc_tmp);
  return out_slot;
}
