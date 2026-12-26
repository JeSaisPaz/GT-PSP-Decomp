/* GT PSP EBOOT 0x002cb49c - drain the other bank's sound queue and post the next callback */
#include "r5u_core.h"

void r5u_core_002cb49c(R5uObj_002cb49c_value *value)
{
  R5uObj_002cb49c_queue *queue;
  R5uObj_002cb49c_ptr *entry2;
  R5uObj_002cb49c_tmp *block;
  u8 *entry;
  s32 n;
  r5u_callee_00318468();
  r5u_callee_003183f8();
  r5u_callee_00318374();
  queue = (R5uObj_002cb49c_queue *) ((u8 *) value + ((value->f_f8 ^ 1) * 0x18) + 0x80);
  entry = GT_LOAD_P(u8, queue->f_18);
  if (entry == GT_LOAD_P(u8, queue->f_10))
  {
    label_1:
    queue->f_1c = 0;
    r5u_callee_002bbf20(r5u_arru8_005731d0, r5u_code_002bbc38);
    return;
  }
  do
  {
    if (entry == GT_LOAD_P(u8, queue->f_14))
    {
      block = (R5uObj_002cb49c_tmp *) entry;
      entry = (u8 *) GT_LOAD_P(R5uObj_002cb49c_tmp, block->f_80);
      GT_STORE_P(queue->f_18 , entry + 0x78);
      GT_STORE_P(queue->f_14 , entry);
    }
    else
    {
      GT_STORE_P(queue->f_18 , entry - 8);
    }
    entry2 = GT_LOAD_P(R5uObj_002cb49c_ptr, ((R5uNode_002cb49c *) GT_LOAD_P(u8, queue->f_18))->f_4);
    if (entry2 == 0)
    {
      label_2:
      entry = GT_LOAD_P(u8, queue->f_18);
    }
    else
    {
      n = entry2->f_4;
      entry2->f_4 = n - 1;
      if (n == 1)
      {
        GT_LOAD_FN(R5uVfn_002cb49c_1, GT_LOAD_P(R5uVt_002cb49c_ptr, entry2->f_0)->f_8)(entry2);
        n = entry2->f_8;
        entry2->f_8 = n - 1;
        if (n == 1)
        {
          GT_LOAD_FN(R5uVfn_002cb49c_1, GT_LOAD_P(R5uVt_002cb49c_ptr, entry2->f_0)->f_c)(entry2);
          goto label_2;
        }
        entry = GT_LOAD_P(u8, queue->f_18);
      }
      else
      {
        entry = GT_LOAD_P(u8, queue->f_18);
      }
    }
    if (entry == GT_LOAD_P(u8, queue->f_10))
      goto label_1;
    entry = GT_LOAD_P(u8, queue->f_18);
  }
  while (1);
}
