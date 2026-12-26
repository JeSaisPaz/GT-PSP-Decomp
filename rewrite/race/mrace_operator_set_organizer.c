/* GT PSP EBOOT 0x00020E88 - mrace_operator_set_organizer. */
#include "race.h"

void mrace_operator_set_organizer(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue organizer;
    RaceOperatorHandle *h;
    OrganizerHandle *organizer_handle;

    (void)out;
    if (argc < 1)
        return;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    adhoc_as_class_000257a8(&organizer, argv);
    if (GT_LOAD_P(GtHObject, organizer.object) == 0)
        gt_hvalue_throw(s_MOrganizer_00495b5c);
    organizer_handle = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, organizer.object));
    race_operator_set_organizer(h, organizer_handle);
    gt_hvalue_release(&organizer);
}
