/* GT PSP EBOOT 0x0037e318 - push an entry onto its bucket list */
#include "r7_audio.h"

void audio_bucket_push_front_0037e318(R7AuBucketTable *table, R7AuListEntry *entry)
{
    GT_PTR32(R7AuListEntry) *slot;

    if (entry != 0) {
        slot = &GT_LOAD_P(GT_PTR32(R7AuListEntry), table->buckets)[entry->bucket];
        GT_STORE_P(entry->next , GT_LOAD_P(R7AuListEntry, *slot));
        GT_STORE_P(*slot, entry);
    }
}
