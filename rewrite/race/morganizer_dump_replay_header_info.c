/* GT PSP EBOOT 0x000259A4 - morganizer_dump_replay_header_info. */
#include "race.h"

void morganizer_dump_replay_header_info(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue blob;
    OrganizerHandle *h;
    GtMBlobData *blob_data;

    (void)out;
    if (argc <= 0)
        return;
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    mblob_from_arg_002409b8(&blob, argv);
    if (GT_LOAD_P(GtHObject, blob.object) == 0)
        gt_hvalue_throw(s_MBlob_00496304);
    blob_data = (GtMBlobData *)GT_LOAD_P(GtHObject, blob.object);
    organizer_replay_buffer_dump_0005a164(h, GT_LOAD_P(const void, blob_data->data), blob_data->size);
    gt_hvalue_release(&blob);
}
