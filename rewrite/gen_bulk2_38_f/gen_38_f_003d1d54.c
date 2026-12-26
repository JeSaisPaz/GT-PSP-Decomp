/* GT PSP EBOOT 0x003d1d54 - find the matching string entry in a balanced tree by length and bytes */
#include "gen_bulk2_38_f.h"

GenObj_38_f_003d1d54_ptr *gen_38_f_003d1d54(GenObj_38_f_arg0_f33dc9 *container, GenObj_38_f_arg1_9eba0d *key)
{
  GenObj_38_f_003d1d54_ptr *node;
  void *key_data;
  u32 entry_size;
  u32 key_size;
  u32 *compare_size;
  u32 *node_size_ptr;
  u32 *key_size_ptr;
  s32 compare_result;

  node = GT_LOAD_P(GenObj_38_f_003d1d54_ptr, container->f_98);
  if ((void *)node != (void *)&container->f_98)
  {
    key_data = GT_LOAD_P(void, key->f_0);
    do
    {
      entry_size = *((u32 *)(void *)((u8 *)GT_LOAD_P(void, node->f_8) - 0xc));
      node_size_ptr = &entry_size;
      key_size = *((u32 *)(void *)((u8 *)key_data - 0xc));
      key_size_ptr = &key_size;
      compare_size = node_size_ptr;
      if (entry_size <= key_size)
      {
        compare_size = node_size_ptr;
      }
      else
      {
        compare_size = key_size_ptr;
      }
      compare_result = gen_callee_00332170(GT_LOAD_P(void, node->f_8), key_data, *compare_size);
      if (compare_result == 0)
      {
        if (entry_size == key_size)
        {
          return node;
        }
        node = GT_LOAD_P(GenObj_38_f_003d1d54_ptr, node->f_0);
      }
      else
      {
        node = GT_LOAD_P(GenObj_38_f_003d1d54_ptr, node->f_0);
      }
    }
    while ((void *)&container->f_98 != (void *)node);
  }
  return node;
}
