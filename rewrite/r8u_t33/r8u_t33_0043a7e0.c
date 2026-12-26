/* GT PSP EBOOT 0x0043a7e0 - insert a key/float pair into a sorted backward range. */
#include "r8u_t33.h"

void r8u_t33_0043a7e0(struct R8uT33Pair *slot, const struct R8uT33Pair *item)
{
  float value = item->value;
  u32 key = item->key;

  while (value < (slot - 1)->value)
  {
    slot->key = (slot - 1)->key;
    slot->value = (slot - 1)->value;
    slot--;
  }
  slot->key = key;
  slot->value = value;
}
