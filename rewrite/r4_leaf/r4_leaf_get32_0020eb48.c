/* GT PSP EBOOT 0x0020eb48 - load word at +432. */
#include "r4_leaf.h"

float r4_leaf_get32_0020eb48(void *self)
{
    const R4LeafFloat432 *view = self;
    return view->value;
}
