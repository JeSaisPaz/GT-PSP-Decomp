/* GT PSP EBOOT 0x0014D914 - set both halfwords of the pair to 1. */
#include "r3_batch.h"

void leaf_0014d914_set_both_halves(R3HalfPair *self)
{
    r3_fn_0014d8f4(self, 1u);
    r3_fn_0014d904(self, 1u);
}
