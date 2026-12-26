/* 0x002C72F4: module init wrapper for the savedata utility refcount. */
#include "save.h"

void save_util_ref_inc(void)
{
    save_util_refcount(1, 0xFFFFu);
}
