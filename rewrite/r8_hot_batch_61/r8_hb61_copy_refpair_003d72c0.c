/* GT PSP EBOOT 0x003d72c0 - copies a two-word reference pair and keeps the target refcount */
#include "r8_hot_batch_61.h"

void r8_hb61_copy_refpair_003d72c0(R8RefPair *dst, const R8RefPair *src)
{
    dst->word0 = src->word0;
    GT_STORE_P(dst->ref , GT_LOAD_P(R8Counted, src->ref));
    if (GT_LOAD_P(R8Counted, src->ref) != 0)
        GT_LOAD_P(R8Counted, src->ref)->count = GT_LOAD_P(R8Counted, src->ref)->count + 1u;
}
