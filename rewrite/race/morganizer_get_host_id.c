/* GT PSP EBOOT 0x0002FD44 - morganizer_get_host_id. */
#include "race.h"

u32 morganizer_get_host_id(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue user;
    OrganizerHandle *h;
    RaceState *state;
    u32 user_id;
    s32 matched;

    (void)argc;
    (void)argv;
    gt_hvalue_new_mpdi_network_user_id_00229a98(&user);
    adhoc_as_class_000257a8(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MOrganizer_004962f8);
    h = core_accessors_000254d0((MOrganizer *)GT_LOAD_P(GtHObject, self.object));
    state = core_accessors_0005adf8(h);
    if (GT_LOAD_P(GtHObject, user.object) == 0)
        gt_hvalue_throw(s_MPDINetworkUserId_00497464);
    user_id = mpdi_network_user_id_value_002291b8(GT_LOAD_P(GtHObject, user.object));
    matched = race_state_host_matches_000d5f2c(state, user_id);
    gt_hvalue_release(&self);
    if (matched != 0 && out != &user)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, user.object));
    return gt_hvalue_release(&user);
}
