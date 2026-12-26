/* GT PSP EBOOT 0x000eb524 - adapted tail operation */
#include "r2_tail_ops.h"
void r2_tail_000eb524_op(void *object1)
{
  (void) object1;
    s32 value;
    s32 value_b;
    value_b = 3;
    do {
        value = value_b != 0;
        value_b = value_b + -1;
    } while (value);
    r2_ext_000eb448(object1);
    return;
}
