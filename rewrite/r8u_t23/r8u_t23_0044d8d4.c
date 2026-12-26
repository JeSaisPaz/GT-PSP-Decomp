/* GT PSP EBOOT 0x0044d8d4 - leaf helper */
#include "r8u_t23.h"

GenObj_t23_0044d8d4_tmp *r8u_t23_0044d8d4(GenObj_t23_arg0_7949df *value, GenObj_t23_arg1_943a3c *value2, GenObj_t23_arg2_60045a *object3)
{
  s8 state;
  u8 state2;
  u8 state3;
  s8 state4;
  GenObj_t23_0044d8d4_tmp *entry;
  GenObj_t23_0044d8d4_tmp2 *entry2;
  void *node_after = 0;
  u32 cursor;
  u32 cursor2;
  u32 cursor3;
  u32 idx;
  u8 *cursor4;
  u8 *cursor5;
  if ((((void *) value) + 4) == value2)
  {
    if (value->f_14 == 0)
    {
      label_1:
      entry = gt_ptr_from_u32((u32) gen_callee_0044d5b4(value, object3));

      return entry;
    }
    entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_10);
    if (((u8) entry->f_10) == '\0')
    {
      if (object3->f_0 != '\0')
        goto label_2;
    }
    else
      if (object3->f_0 == '\0')
      goto label_1;
    cursor2 = entry->f_18;
    cursor3 = object3->f_8;
    if (cursor3 <= cursor2)
    {
      if (cursor2 <= cursor3)
      {
        if (0 < (s32) cursor2)
        {
          cursor5 = GT_LOAD_P(void, entry->f_14);
          cursor4 = GT_LOAD_P(void, object3->f_4);
          state2 = *cursor5;
          state3 = *cursor4;
          if (state2 < state3)
            goto label_2;
          idx = 0;
          if (state2 <= state3)
          {
            do
            {
              idx = idx + 1;
              if (cursor2 == idx)
                break;
              state2 = cursor5[idx];
              state3 = cursor4[idx];
              if (state2 < state3)
                goto label_2;
            }
            while (state2 <= state3);
          }
        }
        if (0 < (s32) cursor3)
        {
          cursor5 = GT_LOAD_P(void, object3->f_4);
          cursor4 = GT_LOAD_P(void, entry->f_14);
          state2 = *cursor5;
          state3 = *cursor4;
          if ((state3 <= state2) && ((idx = 0, state2 <= state3)))
          {
            while (1)
            {
              idx = idx + 1;
              if (cursor3 == idx)
                break;
              state2 = cursor5[idx];
              state3 = cursor4[idx];
              if ((state2 < state3) || (state3 < state2))
                break;
            }

          }
        }
      }
      goto label_1;
    }
    goto label_2;
  }
  state = object3->f_0;
  if (state == '\0')
  {
    if (((u8) value2->f_10) == '\0')
      goto label_3;
    entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_c);
    label_4:
    node_after = (void *) value2;

    if ((void *) entry != (void *) value2)
    {
      entry = gen_callee_0035b174(value2);
      if (((u8) entry->f_10) == '\0')
      {
        if (object3->f_0 == '\0')
          goto label_5;
        cursor3 = entry->f_c;
      }
      else
      {
        if (object3->f_0 == '\0')
          goto label_6;
        label_5:
        cursor3 = entry->f_18;

        cursor2 = object3->f_8;
        if (cursor2 <= cursor3)
        {
          if (cursor2 < cursor3)
            goto label_6;
          if (0 < cursor3)
          {
            cursor5 = GT_LOAD_P(void, entry->f_14);
            cursor4 = GT_LOAD_P(void, object3->f_4);
            state2 = *cursor5;
            state3 = *cursor4;
            if (state2 < state3)
            {
              cursor3 = entry->f_c;
              goto label_7;
            }
            cursor = 0;
            if (state2 <= state3)
            {
              do
              {
                cursor = cursor + 1;
                if (cursor3 == cursor)
                  break;
                state2 = cursor5[cursor];
                state3 = cursor4[cursor];
                if (state2 < state3)
                {
                  cursor3 = entry->f_c;
                  goto label_7;
                }
              }
              while (state2 <= state3);
            }
          }
          if (0 < (s32) cursor2)
          {
            cursor5 = GT_LOAD_P(void, object3->f_4);
            cursor4 = GT_LOAD_P(void, entry->f_14);
            state2 = *cursor5;
            state3 = *cursor4;
            if ((state3 <= state2) && ((idx = 0, state2 <= state3)))
            {
              while (1)
              {
                idx = idx + 1;
                if (cursor2 == idx)
                  break;
                state2 = cursor5[idx];
                state3 = cursor4[idx];
                if ((state2 < state3) || (state3 < state2))
                  break;
              }

            }
          }
          label_6:
          entry = gt_ptr_from_u32((u32) gen_callee_0044d5b4(value, object3));

          return entry;
        }
        cursor3 = entry->f_c;
      }
      label_7:
      if (cursor3 == 0)
      {
        label_2:
        entry = gen_callee_0044d360(value, 0, entry, object3);

        return entry;
      }

    }
    label_8:
    entry = gen_callee2_0044d360(value, node_after, node_after, object3);

  }
  else
  {
    if (((u8) value2->f_10) == '\0')
    {
      state4 = ((u8) value2->f_10);
    }
    else
    {
      label_3:
      cursor2 = object3->f_8;

      cursor3 = value2->f_18;
      if (cursor2 < cursor3)
      {
        entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_c);
        goto label_4;
      }
      if (cursor3 < cursor2)
      {
        state4 = ((u8) value2->f_10);
      }
      else
      {
        if (0 < (s32) cursor2)
        {
          cursor5 = GT_LOAD_P(void, object3->f_4);
          cursor4 = GT_LOAD_P(void, value2->f_14);
          state2 = *cursor5;
          state3 = *cursor4;
          if (state2 < state3)
          {
            entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_c);
            goto label_4;
          }
          idx = 0;
          if (state2 <= state3)
          {
            do
            {
              idx = idx + 1;
              if (cursor2 == idx)
                break;
              state2 = cursor5[idx];
              state3 = cursor4[idx];
              if (state2 < state3)
              {
                entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_c);
                goto label_4;
              }
            }
            while (state2 <= state3);
          }
        }
        if (cursor3 < 1)
        {
          state4 = ((u8) value2->f_10);
        }
        else
        {
          cursor5 = GT_LOAD_P(void, value2->f_14);
          cursor4 = GT_LOAD_P(void, object3->f_4);
          state2 = *cursor5;
          state3 = *cursor4;
          if (state2 < state3)
          {
            state4 = ((u8) value2->f_10);
          }
          else
          {
            idx = 0;
            if (state3 < state2)
            {
              state4 = ((u8) value2->f_10);
            }
            else
            {
              do
              {
                idx = idx + 1;
                if (cursor3 == idx)
                {
                  state4 = ((u8) value2->f_10);
                  goto label_9;
                }
                state2 = cursor5[idx];
                state3 = cursor4[idx];
                if (state2 < state3)
                {
                  state4 = ((u8) value2->f_10);
                  goto label_9;
                }
              }
              while (state2 <= state3);
              state4 = ((u8) value2->f_10);
            }
          }
        }
      }
    }
    label_9:
    if (state4 == '\0')
    {
      if (state == '\0')
        goto label_10;
      entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_10);
    }
    else
    {
      if (state == '\0')
      {
        return (void *) value2;
      }
      label_10:
      cursor2 = value2->f_18;

      cursor3 = object3->f_8;
      if (cursor2 < cursor3)
      {
        entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_10);
      }
      else
      {
        if (cursor3 < cursor2)
        {
          return (void *) value2;
        }
        if (cursor2 < 1)
        {
          label_11:
          if (cursor3 < 1)
          {
            return (void *) value2;
          }

          cursor5 = GT_LOAD_P(void, object3->f_4);
          cursor4 = GT_LOAD_P(void, value2->f_14);
          state2 = *cursor5;
          state3 = *cursor4;
          if (state2 < state3)
          {
            return (void *) value2;
          }
          idx = 0;
          if (state3 < state2)
          {
            return (void *) value2;
          }
          while (1)
          {
            idx = idx + 1;
            if (cursor3 == idx)
            {
              return (void *) value2;
            }
            state2 = cursor5[idx];
            state3 = cursor4[idx];
            if (state2 < state3)
              break;
            if (state3 < state2)
            {
              return (void *) value2;
            }
          }

          return (void *) value2;
        }
        cursor5 = GT_LOAD_P(void, value2->f_14);
        cursor4 = GT_LOAD_P(void, object3->f_4);
        state2 = *cursor5;
        state3 = *cursor4;
        if (state3 <= state2)
        {
          idx = 0;
          if (state2 <= state3)
          {
            do
            {
              idx = idx + 1;
              if (cursor2 == idx)
                break;
              state2 = cursor5[idx];
              state3 = cursor4[idx];
              if (state2 < state3)
              {
                entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_10);
                goto label_12;
              }
            }
            while (state2 <= state3);
          }
          goto label_11;
        }
        entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value->f_10);
      }
    }

    label_12:
    if ((void *) entry != (void *) value2)
    {
      entry2 = gen_callee_0035b100(value2);
      if (object3->f_0 == '\0')
      {
        if (((u8) entry2->f_10) == '\0')
          goto label_13;
        entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value2->f_c);
      }
      else
      {
        if (((u8) entry2->f_10) == '\0')
          goto label_14;
        label_13:
        cursor2 = object3->f_8;

        cursor3 = entry2->f_18;
        if (cursor3 <= cursor2)
        {
          if (cursor3 < cursor2)
            goto label_14;
          if (0 < (s32) cursor2)
          {
            cursor5 = GT_LOAD_P(void, object3->f_4);
            cursor4 = GT_LOAD_P(void, entry2->f_14);
            state2 = *cursor5;
            state3 = *cursor4;
            if (state2 < state3)
            {
              entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value2->f_c);
              goto label_15;
            }
            idx = 0;
            if (state2 <= state3)
            {
              do
              {
                idx = idx + 1;
                if (cursor2 == idx)
                  break;
                state2 = cursor5[idx];
                state3 = cursor4[idx];
                if (state2 < state3)
                {
                  entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value2->f_c);
                  goto label_15;
                }
              }
              while (state2 <= state3);
            }
          }
          if (0 < (s32) cursor3)
          {
            cursor5 = GT_LOAD_P(void, entry2->f_14);
            cursor4 = GT_LOAD_P(void, object3->f_4);
            state2 = *cursor5;
            state3 = *cursor4;
            if ((state3 <= state2) && ((idx = 0, state2 <= state3)))
            {
              while (1)
              {
                idx = idx + 1;
                if (cursor3 == idx)
                  break;
                state2 = cursor5[idx];
                state3 = cursor4[idx];
                if ((state2 < state3) || (state3 < state2))
                  break;
              }

            }
          }
          label_14:
          entry = gt_ptr_from_u32((u32) gen_callee_0044d5b4(value, object3));

          return entry;
        }
        entry = GT_LOAD_P(GenObj_t23_0044d8d4_tmp, value2->f_c);
      }
      label_15:
      if (entry != 0)
        goto label_8;

    }

    entry = gen_callee_0044d360(value, 0, value2, object3);
  }
  return entry;
}
