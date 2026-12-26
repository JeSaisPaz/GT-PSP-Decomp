/* GT PSP EBOOT 0x0030E784 - [vslot 0x50] re-stat a node: store the lookup result in node->stat. */
#include "gtvol.h"

void volume_node_refresh(GtVol *vol, GtFsNode *node)
{
    GtVolFileInfo result;
    GtVolFileInfo info;

    GT_LOAD_FN(GtFn_GtVolVtbl_stat_node, GT_LOAD_P(const GtVolVtbl, vol->vtbl)->stat_node)(&result, vol, node);
    info = result;
    node->stat = info.stat;
}
