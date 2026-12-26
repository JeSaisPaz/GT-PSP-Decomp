/* GT PSP EBOOT 0x002a153c - leaf helper */
#include "r5_up55.h"

void *r5_up55_002a153c(void *source, R5Up55PathRef *other, R5Up55PathRef *third)
{
  s8 scratch;
  s8 other_path[1024];
  s8 third_path[1024];
  s8 outcome[1039];
  s8 *other_cursor;
  s8 *third_cursor;
  s8 *result_cursor;
  s8 other_ch;
  s8 ch;
  s32 slash_pos;
  s32 matched;
  s32 truncated;
  u32 string_header_word;

  string_header_word = ((u32) (u8) GT_LOAD_P(s8, third->text)[-12]) |
      (((u32) (u8) GT_LOAD_P(s8, third->text)[-11]) << 8) |
      (((u32) (u8) GT_LOAD_P(s8, third->text)[-10]) << 16) |
      (((u32) (u8) GT_LOAD_P(s8, third->text)[-9]) << 24);
  if (string_header_word == 0)
  {
    gen_callee_153c_00384f44(source, third);
  }
  else
  {
    slash_pos = (s32) gen_callee_153c_002a03cc(third);
    if (slash_pos == 0)
    {
      gen_callee_153c_00384f44(source, third);
    }
    else
    {
      callee_002a0c64(other_path, GT_LOAD_P(s8, other->text));
      callee_002a0c64(third_path, GT_LOAD_P(s8, third->text));
      if (third_path[0] == '\0')
      {
        outcome[0] = '\0';
      }
      else
      {
        other_cursor = other_path;
        third_cursor = third_path;
        other_ch = other_path[0];
        if (other_ch == '\0')
        {
          slash_pos = 0;
          goto relative_path;
        }
        if (other_ch == third_path[0])
        {
          slash_pos = 0;
          matched = 0;
          do
          {
            other_cursor = other_cursor + 1;
            ch = *other_cursor;
            if (other_ch == '/')
            {
              slash_pos = matched;
            }
            third_cursor = third_cursor + 1;
            if (ch == '\0')
            {
              goto relative_path;
            }
            matched = matched + 1;
          } while ((*third_cursor != '\0') && ((other_ch = ch), *third_cursor == ch));
          result_cursor = outcome;
          if (0 < slash_pos)
          {
            for (;;)
            {
              ch = *other_cursor;
              for (;;)
              {
                if (ch == '\0')
                {
                  if (outcome < result_cursor)
                  {
                    if (result_cursor[-1] == '/')
                    {
                      result_cursor = result_cursor - 1;
                    }
                    ch = *third_cursor;
                  }
                  else
                  {
                    ch = *third_cursor;
                  }
                  third_cursor = third_path + slash_pos;
                  if (ch != '\0')
                  {
                    goto copy_third;
                  }
                  truncated = (outcome < result_cursor);
                  goto terminate_result;
                }
                other_cursor = other_cursor + 1;
                if (ch != '/')
                {
                  break;
                }
                ch = *other_cursor;
              }
              while ((*other_cursor != '/') && (*other_cursor != '\0'))
              {
                other_cursor = other_cursor + 1;
              }
              result_cursor[1] = '.';
              result_cursor[2] = '/';
              result_cursor[0] = '.';
              result_cursor = result_cursor + 3;
            }
          }
        }
        result_cursor = outcome;
        goto copy_third;
relative_path:
        if (*third_cursor == '\0')
        {
          result_cursor = outcome + 1;
          outcome[0] = '.';
        }
        else
        {
          result_cursor = outcome;
          if (*third_cursor != '/')
          {
            third_cursor = third_path + slash_pos;
          }
          if (other_path < other_cursor)
          {
            third_cursor = third_cursor + 1;
          }
        }
copy_third:
        while (*third_cursor != '\0')
        {
          *result_cursor = *third_cursor;
          third_cursor = third_cursor + 1;
          result_cursor = result_cursor + 1;
        }
        truncated = (outcome < result_cursor);
terminate_result:
        if (truncated)
        {
          if (result_cursor[-1] == '/')
          {
            result_cursor = result_cursor - 1;
          }
          *result_cursor = '\0';
        }
        else
        {
          *result_cursor = '\0';
        }
      }
      callee_00381eb8(source, outcome, &scratch);
    }
  }
  return source;
}
