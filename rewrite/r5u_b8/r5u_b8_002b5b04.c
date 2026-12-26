/* GT PSP EBOOT 0x002b5b04 - merge roster into sorted list then flush both. */
#include "r5u_b8.h"

void r5u_b8_002b5b04(void)
{
  R5uB8Node_0057317c *node;
  R5uB8Entry_004fba14 *entry;
  R5uB8Entry_004fba14 *cursor;

  node = GT_LOAD_P(R5uB8Node_0057317c, r5u_ptr_0057317c);
  while (node != 0)
  {
    R5uB8ListObj_0057317c *object;
    u32 key;

    object = GT_LOAD_P(R5uB8ListObj_0057317c, node->f_4);
    key = GT_LOAD_FN(GtFn_R5uB8ListVt_0057317c_f_8, GT_LOAD_P(R5uB8ListVt_0057317c, object->f_0)->f_8)(object);
    entry = GT_LOAD_P(R5uB8Entry_004fba14, r5u_ptr_004fba14);
    if (entry != 0)
    {
      cursor = entry;
      while (key < GT_LOAD_FN(GtFn_R5uB8ListVt_0057317c_f_8, GT_LOAD_P(R5uB8ListVt_0057317c, GT_LOAD_P(R5uB8ListObj_0057317c, cursor->f_0)->f_0)->f_8)(GT_LOAD_P(R5uB8ListObj_0057317c, cursor->f_0)))
      {
        cursor = GT_LOAD_P(R5uB8Entry_004fba14, cursor->f_8);
        if (cursor == 0)
        {
          break;
        }
      }
      entry = cursor;
    }
    r5u_callee_0031bc10(r5u_data_004fba10, entry, &object->f_c);
    node = GT_LOAD_P(R5uB8Node_0057317c, node->f_0);
  }
  for (entry = GT_LOAD_P(R5uB8Entry_004fba14, r5u_ptr_004fba14); entry != 0; entry = GT_LOAD_P(R5uB8Entry_004fba14, entry->f_8))
  {
    R5uB8ListObj_0057317c *object;
    object = GT_LOAD_P(R5uB8ListObj_0057317c, entry->f_0);
    GT_LOAD_FN(GtFn_R5uB8ListVt_0057317c_f_10, GT_LOAD_P(R5uB8ListVt_0057317c, object->f_0)->f_10)(object);
  }
  r5u_callee_002b6264();
}
