/* GT PSP EBOOT 0x0025d018 - run a thread group's queued threads to completion. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *adhoc_thread_group_runner(GT_PTR32(GtAdhocObject) *out_slot, GtAdhocThreadGroup *group)
{
    GtAdhocThreadNode *node;
    GtAdhocObject *thread;
    GT_PTR32(GtAdhocObject) *slot;

    gt_value_nil(out_slot);
    node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
    while (node != &group->sentinel) {
        u32 result;

        if (&group->current_thread != &node->thread) {
            gt_holder_assign(&group->current_thread, GT_LOAD_P(GtAdhocObject, node->thread));
            node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
        }
        gt_thread_list_unlink_00358094(node);
        gt_holder_release(&node->thread);
        gt_free_257c54(node, 0x0c, 4);
        thread = GT_LOAD_P(GtAdhocObject, group->current_thread);
        if (thread == 0)
            gt_assert_fail(s_HThread_004ac1e8);
        result = adhoc_thread_run((GtAdhocThread *)(void *)thread, 0);
        if (result == 1) {
            thread = GT_LOAD_P(GtAdhocObject, group->current_thread);
            if (thread == 0)
                gt_assert_fail(s_HThread_004ac1e8);
            slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop((GtAdhocThread *)(void *)thread);
            if (out_slot != slot)
                gt_holder_assign(out_slot, GT_LOAD_P(GtAdhocObject, *slot));
            node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
        } else if (result == 0) {
            thread = GT_LOAD_P(GtAdhocObject, group->current_thread);
            if (thread == 0)
                gt_assert_fail(s_HThread_004ac1e8);
            slot = (GT_PTR32(GtAdhocObject) *)adhoc_frame_result_slot((GtAdhocThread *)(void *)thread);
            if (out_slot != slot)
                gt_holder_assign(out_slot, GT_LOAD_P(GtAdhocObject, *slot));
            node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
        } else if (result == 2) {
            GtAdhocThreadNode *entry;
            GtAdhocObject *nil GT_SLOT_INIT;

            entry = (GtAdhocThreadNode *)gt_alloc(0x0c, 4);
            if (entry != 0)
                gt_holder_copy_thunk_0025dbd0(&entry->thread, &group->current_thread);
            gt_thread_list_append_00358078(entry, &group->sentinel);
            thread = GT_LOAD_P(GtAdhocObject, group->current_thread);
            if (thread == 0)
                gt_assert_fail(s_HThread_004ac1e8);
            nil = 0;
            gt_value_nil(&nil);
            adhoc_frame_set_result((GtAdhocThread *)(void *)thread, &nil);
            gt_holder_release(&nil);
            node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
        } else {
            node = GT_LOAD_P(GtAdhocThreadNode, group->sentinel.next);
        }
    }
    return out_slot;
}
