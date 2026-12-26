/* GT PSP EBOOT 0x001921e4 - copy an eight-byte float pair into the indexed destination slot. */
#include "c2r3_ops.h"
void r3ops_001921e4_copy_pair(R3RowCouple *dest_base, u32 index, const R3RowCouple *src)
{
    R3RowCouple *dest = &dest_base[index];
    dest->first = src->first;
    dest->second = src->second;
}
