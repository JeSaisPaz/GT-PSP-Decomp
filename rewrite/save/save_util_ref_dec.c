/* 0x002C7300: module fini wrapper for the savedata utility refcount. */
#include "save.h"

void save_util_ref_dec(void)
{
    save_util_refcount(0, 0xFFFFu);
}
