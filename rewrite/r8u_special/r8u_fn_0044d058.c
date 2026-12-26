/* GT PSP EBOOT 0x0044d058 - lower_bound walk of the string-keyed tree plus equality check */
#include "r8u_special.h"

R8uNode0044cf00 *r8u_fn_0044d058(R8uTree0044cf00 *tree, R8uStr0044cf00 *key)
{
    R8uNode0044cf00 *header = &tree->header;
    R8uNode0044cf00 *candidate = header;
    R8uNode0044cf00 *node = GT_LOAD_P(R8uNode0044cf00, tree->header.parent);

    if (node != 0) {
        do {
            R8uNode0044cf00 *next;

            if (node->key.flag == 0) {
                if (key->flag == 0)
                    goto compare;
                next = GT_LOAD_P(R8uNode0044cf00, node->right);
            } else {
                if (key->flag != 0)
                    goto compare;
                next = GT_LOAD_P(R8uNode0044cf00, node->left);
            update_candidate:
                candidate = node;
            }
            goto advance;
compare:
            {
                s32 klen = key->len;
                s32 nlen = node->key.len;

                if (klen <= nlen) {
                    if (klen < nlen) {
                        next = GT_LOAD_P(R8uNode0044cf00, node->left);
                        goto update_candidate;
                    }
                    if (0 < nlen) {
                        u8 *a = GT_LOAD_P(u8, node->key.data);
                        u8 *b = GT_LOAD_P(u8, key->data);
                        u8 ca = a[0];
                        u8 cb = b[0];
                        s32 i = 0;

                        if (ca < cb) {
                            next = GT_LOAD_P(R8uNode0044cf00, node->right);
                            goto advance;
                        }
                        if (ca <= cb) {
                            do {
                                i++;
                                if (nlen == i)
                                    break;
                                ca = a[i];
                                cb = b[i];
                                if (ca < cb) {
                                    next = GT_LOAD_P(R8uNode0044cf00, node->right);
                                    goto advance;
                                }
                            } while (ca <= cb);
                        }
                    }
                    if (klen < 1) {
                        next = GT_LOAD_P(R8uNode0044cf00, node->left);
                    } else {
                        u8 *b = GT_LOAD_P(u8, key->data);
                        u8 *a = GT_LOAD_P(u8, node->key.data);
                        u8 ca = a[0];
                        u8 cb = b[0];

                        if (cb < ca) {
                            next = GT_LOAD_P(R8uNode0044cf00, node->left);
                        } else if (ca < cb) {
                            next = GT_LOAD_P(R8uNode0044cf00, node->left);
                        } else {
                            s32 i = 0;
                            do {
                                i++;
                                if (klen == i) {
                                    next = GT_LOAD_P(R8uNode0044cf00, node->left);
                                    goto update_candidate;
                                }
                                cb = b[i];
                                ca = a[i];
                                if (cb < ca) {
                                    next = GT_LOAD_P(R8uNode0044cf00, node->left);
                                    goto update_candidate;
                                }
                            } while (cb <= ca);
                            next = GT_LOAD_P(R8uNode0044cf00, node->left);
                        }
                    }
                    goto update_candidate;
                }
                next = GT_LOAD_P(R8uNode0044cf00, node->right);
            }
advance:
            node = next;
        } while (node != 0);
    }
    if (candidate != header) {
        if (key->flag == 0) {
            if (candidate->key.flag != 0)
                return header;
        } else if (candidate->key.flag == 0) {
            return candidate;
        }
        {
            s32 klen = key->len;
            s32 clen = candidate->key.len;

            if (clen <= klen) {
                if (clen < klen)
                    return candidate;
                if (0 < klen) {
                    u8 *b = GT_LOAD_P(u8, key->data);
                    u8 *a = GT_LOAD_P(u8, candidate->key.data);
                    u8 cb = b[0];
                    u8 ca = a[0];
                    s32 i = 0;

                    if (cb < ca)
                        return header;
                    if (cb <= ca) {
                        do {
                            i++;
                            if (klen == i)
                                break;
                            cb = b[i];
                            ca = a[i];
                            if (cb < ca)
                                return header;
                        } while (cb <= ca);
                    }
                }
                if (clen < 1)
                    return candidate;
                {
                    u8 *a = GT_LOAD_P(u8, candidate->key.data);
                    u8 *b = GT_LOAD_P(u8, key->data);
                    u8 ca = a[0];
                    u8 cb = b[0];
                    s32 i = 0;

                    if (ca < cb)
                        return candidate;
                    if (cb < ca)
                        return candidate;
                    for (;;) {
                        i++;
                        if (clen == i)
                            return candidate;
                        ca = a[i];
                        cb = b[i];
                        if (ca < cb)
                            break;
                        if (cb < ca)
                            return candidate;
                    }
                    return candidate;
                }
            }
        }
    }
    return header;
}
