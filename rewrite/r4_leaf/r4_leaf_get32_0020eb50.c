/* GT PSP EBOOT 0x0020eb50 - load word at +436. */
#include "r4_leaf.h"

float r4_leaf_get32_0020eb50(void *self)
{
    const R4LeafFloat436 *view = self;
    return view->value;
}
