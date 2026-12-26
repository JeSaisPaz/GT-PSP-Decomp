/* GT PSP EBOOT 0x001b4ba0 - tail call with words at +0x0c and +0x10. */
#include "c2r3_leaf.h"
u32 r3leaf_001b4ba0_list_head(R3HLeafWordPairObj *obj)
{
    return fn_001b4a6c(obj, obj->word_00c, obj->word_010);
}
