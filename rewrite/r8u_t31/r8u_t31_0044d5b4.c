/* GT PSP EBOOT 0x0044d5b4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u64 r8u_t31_0044d5b4(GenObj_t31_arg0_d310d9 *value, GenObj_t31_arg1_cd6980 *object2)
{
  GenFrame_0044d5b4 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u8 state;
  u8 state2;
  u8 word;
  u8 word2;
  void *cursor;
  GenObj_t31_0044d5b4_tmp2 *entry;
  void *handle;
  void *cursor2;
  void *cursor3;
  u8 *cursor4;
  u8 *cursor5;
  cursor = R8U_P(R8U_A((void *) value) + 4);
  if (GT_LOAD_P(GenObj_t31_0044d5b4_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_t31_0044d5b4_tmp2, value->f_8);
    do
    {
      if (object2->f_0 == '\0')
      {
        if (((u8) entry->f_10) == '\0')
        {
          label_1:
          cursor = GT_LOAD_P(void, object2->f_8);

          handle = GT_LOAD_P(void, entry->f_18);
          if (R8U_A(handle) <= R8U_A(cursor))
          {
            if (R8U_A(handle) < R8U_A(cursor))
            {
              cursor = GT_LOAD_P(void, entry->f_c);
            }
            else
            {
              if (0 < R8U_A(cursor))
              {
                cursor5 = GT_LOAD_P(void, object2->f_4);
                cursor4 = GT_LOAD_P(void, entry->f_14);
                state = *cursor5;
                state2 = *cursor4;
                if (state < state2)
                {
                  cursor = GT_LOAD_P(void, entry->f_8);
                  goto label_2;
                }
                cursor3 = 0;
                if (state <= state2)
                {
                  do
                  {
                    cursor3 = R8U_P(R8U_A((void *) cursor3) + 1);
                    if (R8U_A(cursor) == R8U_A(cursor3))
                      break;
                    state = cursor5[R8U_A(cursor3)];
                    state2 = cursor4[R8U_A(cursor3)];
                    if (state < state2)
                    {
                      cursor = GT_LOAD_P(void, entry->f_8);
                      goto label_2;
                    }
                  }
                  while (state <= state2);
                }
              }
              if (R8U_A(handle) < 1)
              {
                cursor = GT_LOAD_P(void, entry->f_c);
              }
              else
              {
                cursor5 = GT_LOAD_P(void, entry->f_14);
                cursor4 = GT_LOAD_P(void, object2->f_4);
                state = *cursor5;
                state2 = *cursor4;
                if (state < state2)
                {
                  cursor = GT_LOAD_P(void, entry->f_c);
                }
                else
                {
                  cursor = 0;
                  if (state2 < state)
                  {
                    cursor = GT_LOAD_P(void, entry->f_c);
                  }
                  else
                  {
                    do
                    {
                      cursor = R8U_P(R8U_A((void *) cursor) + 1);
                      if (R8U_A(handle) == R8U_A(cursor))
                      {
                        cursor = GT_LOAD_P(void, entry->f_c);
                        goto label_3;
                      }
                      state = cursor5[R8U_A(cursor)];
                      state2 = cursor4[R8U_A(cursor)];
                      if (state < state2)
                      {
                        cursor = GT_LOAD_P(void, entry->f_c);
                        goto label_3;
                      }
                    }
                    while (state <= state2);
                    cursor = GT_LOAD_P(void, entry->f_c);
                  }
                }
              }
            }
            goto label_3;
          }
          cursor = GT_LOAD_P(void, entry->f_8);
        }
        else
        {
          cursor = GT_LOAD_P(void, entry->f_8);
        }
        label_2:
        word = 1;

      }
      else
      {
        if (((u8) entry->f_10) != '\0')
          goto label_1;
        cursor = GT_LOAD_P(void, entry->f_c);
        label_3:
        word = 0;

      }
      if (cursor == 0)
        goto label_4;
      entry = cursor;
    }
    while (1);
  }
  label_5:
  if (R8U_A(cursor) != R8U_A(GT_LOAD_P(void, value->f_c)))
  {
    entry = gen_callee2_0035b174(cursor);
    goto label_6;
  }

  label_7:
  entry = gen_callee_0044d360(value, 0, cursor, object2);

  word2 = 1;
  label_8:
  frame.f_2c = (((u32) (((u32) ((((u32) frame.f_2c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) word2) & 255);

  label_9:
  return (((u64) frame.f_2c) << 32) | ((u32) R8U_A(entry));

  label_4:
  cursor = entry;

  if (word)
    goto label_5;
  label_6:
  if (((u8) entry->f_10) == '\0')
  {
    if (object2->f_0 == '\0')
      goto label_10;
    goto label_7;
  }

  word2 = 0;
  if (object2->f_0 != '\0')
  {
    label_10:
    handle = GT_LOAD_P(void, entry->f_18);

    cursor3 = GT_LOAD_P(void, object2->f_8);
    if (R8U_A(handle) < R8U_A(cursor3))
      goto label_7;
    word2 = 0;
    if (R8U_A(handle) <= R8U_A(cursor3))
    {
      if (0 < R8U_A(handle))
      {
        cursor5 = GT_LOAD_P(void, entry->f_14);
        cursor4 = GT_LOAD_P(void, object2->f_4);
        state = *cursor5;
        state2 = *cursor4;
        if (state < state2)
          goto label_7;
        cursor2 = 0;
        if (state <= state2)
        {
          do
          {
            cursor2 = R8U_P(R8U_A((void *) cursor2) + 1);
            if (R8U_A(handle) == R8U_A(cursor2))
              break;
            state = cursor5[R8U_A(cursor2)];
            state2 = cursor4[R8U_A(cursor2)];
            if (state < state2)
              goto label_7;
          }
          while (state <= state2);
        }
      }
      word2 = 0;
      if (0 < R8U_A(cursor3))
      {
        cursor5 = GT_LOAD_P(void, object2->f_4);
        cursor4 = GT_LOAD_P(void, entry->f_14);
        state = *cursor5;
        state2 = *cursor4;
        word2 = 0;
        if (state2 <= state)
        {
          cursor = 0;
          if (state <= state2)
          {
            do
            {
              cursor = R8U_P(R8U_A((void *) cursor) + 1);
              if (R8U_A(cursor3) == R8U_A(cursor))
              {
                word2 = 0;
                goto label_8;
              }
              state = cursor5[R8U_A(cursor)];
              state2 = cursor4[R8U_A(cursor)];
              word2 = 0;
              if (state < state2)
                goto label_8;
            }
            while (state <= state2);
            frame.f_2c = frame.f_2c & 0xffffff00;
            goto label_9;
          }
          word2 = 0;
        }
      }
    }
  }
  goto label_8;
}
