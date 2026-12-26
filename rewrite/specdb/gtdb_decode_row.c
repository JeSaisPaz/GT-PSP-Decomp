/* GT PSP EBOOT 0x00134940 - Decode one compressed GTDB row into a row_size byte buffer. */
#include "specdb.h"

void gtdb_decode_row(GtSpecDataTable *table, const u8 *row, u8 *out)
{
    u8 descriptor[480];
    gtdb_decode_descriptor(table, row, descriptor);
    gtdb_expand_descriptor(table, descriptor, out);
}
