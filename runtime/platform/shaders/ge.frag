#version 450
// Exact PSP GE per-fragment pipeline on raw Vulkan. Built twice from this
// source: default uses copy-to-texture snapshot samplers (uSnapColor/uSnapDepth);
// -DFRAMEBUFFER_FETCH uses subpass input attachments on the colour/depth
// attachments under VK_EXT_rasterization_order_attachment_access.
// Every blend equation/factor, logic op, colour/alpha/stencil test and
// coupling, 16-bit framebuffer quantisation, dither, depth range and vertex
// attribute stage matches runtime/ge/softraster (draw() path). MSAA/coverage
// and float-vs-GE-plane attribute interpolation are GPU-mode properties
// (ledger). MIT licensed; own code.
#ifdef FRAMEBUFFER_FETCH
layout(input_attachment_index = 0, set = 0, binding = 0) uniform subpassInput uColor;
layout(input_attachment_index = 1, set = 0, binding = 1) uniform subpassInput uDepth;
#else
layout(set = 0, binding = 0) uniform sampler2D uSnapColor;
layout(set = 0, binding = 1) uniform sampler2D uSnapDepth;
#endif
layout(set = 0, binding = 2) uniform sampler2D uTex;

layout(std140, set = 0, binding = 3) uniform GeUniforms {
    ivec4 u_tex_env;       // RGBA bytes of GE tex_env_color
    ivec4 u_fog_color;     // RGBA bytes of fog colour
    ivec4 u_fix_src;       // RGBA bytes of blend FIX src
    ivec4 u_fix_dst;       // RGBA bytes of blend FIX dst
    ivec4 u_clear_rgba;    // ClearDesc.rgba bytes
    uvec4 u_mode;          // x mode (0 draw,1 clear,2 copy,3 clear-mode draw), y clear channel mask (mode1)
    uvec4 u_tex;           // x active, y func, z use_alpha, w double_color
    uvec4 u_alpha;         // x enable, y func, z ref, w mask
    uvec4 u_color_test;    // x enable, y func, z ref, w mask
    uvec4 u_raster;        // x fb_format, y dither_enable, z logic_enable, w logic_op
    uvec4 u_blend;         // x enable, y equation, z src, w dst
    uvec4 u_depth;         // x test, y write, z func, w clamp
    uvec4 u_stencil;       // x test, y func, z ref, w mask
    uvec4 u_stencil_ops;   // x write_mask, y fail, z zfail, w zpass
    ivec4 u_depth_range;   // x min z16 (lround), y max z16 (lround), z clear z16, w unused
    uvec4 u_sampler;       // x linear, y unused, z wrap_u, w wrap_v
    uvec4 u_tex_size;      // x width, y height, z internal scale, w unused
    ivec4 u_dither[4];     // row y, entries [y*4+x]
    ivec4 u_copy;          // x src_x, y src_y, z dst_x, w dst_y
    uvec4 u_copy2;         // x width, y height, z flip_y, w unused
    uvec4 u_mask;          // x mask_rgb (24 bit), y mask_alpha, z/w unused
    uvec4 u_unused[2];
};

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec3 v_uvq;
layout(location = 2) in float v_fog;

layout(location = 0) out vec4 out_color;
layout(location = 1) out float out_depth;

int clamp255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

int ch(ivec4 c, int i) {
    if (i == 0) return c.r;
    if (i == 1) return c.g;
    if (i == 2) return c.b;
    return c.a;
}

void setCh(inout ivec4 c, int i, int v) {
    if (i == 0) c.r = v;
    else if (i == 1) c.g = v;
    else if (i == 2) c.b = v;
    else c.a = v;
}

int to8Norm(float v) { return int(clamp(floor(v * 255.0 + 0.5), 0.0, 255.0)); }

ivec4 expandBytes(vec4 t) { return ivec4(clamp(floor(t * 255.0 + 0.5), 0.0, 255.0)); }

#ifdef FRAMEBUFFER_FETCH
ivec4 fetchDst() { return expandBytes(subpassLoad(uColor)); }
float fetchStageDepth() { return subpassLoad(uDepth).r; }
#else
ivec4 fetchDst(ivec2 pix) { return expandBytes(texelFetch(uSnapColor, pix, 0)); }
float fetchStageDepth(ivec2 pix) { return texelFetch(uSnapDepth, pix, 0).r; }
#endif

bool compareOp(int func, int lhs, int rhs) {
    switch (func & 7) {
    case 0: return false;
    case 1: return true;
    case 2: return lhs == rhs;
    case 3: return lhs != rhs;
    case 4: return lhs < rhs;
    case 5: return lhs <= rhs;
    case 6: return lhs > rhs;
    default: return lhs >= rhs;
    }
}

int blendTerm(int c, int f) {
    // softraster blend_term(): arithmetic >>10 on the positive product.
    if (f >= 0) return ((2 * c + 1) * (2 * f + 1)) / 1024;
    return -(((2 * c + 1) * (2 * (-f) + 1)) / 1024);
}

int logicOp(int op, int s, int d) {
    switch (op & 15) {
    case 0: return 0;
    case 1: return s & d;
    case 2: return s & (~d & 255);
    case 3: return s;
    case 4: return (~s & 255) & d;
    case 5: return d;
    case 6: return s ^ d;
    case 7: return s | d;
    case 8: return (~(s | d)) & 255;
    case 9: return (~(s ^ d)) & 255;
    case 10: return (~d) & 255;
    case 11: return (s | (~d & 255)) & 255;
    case 12: return (~s) & 255;
    case 13: return ((~s & 255) | d) & 255;
    case 14: return (~(s & d)) & 255;
    default: return 255;
    }
}

int div16(int x) { return x >= 0 ? x / 16 : -((-x + 15) / 16); }

int wrapCoord(int i, int n, bool clampMode) {
    if (clampMode) return clamp(i, 0, min(n, 512) - 1);
    return i & ((n - 1) & 511);
}

// Exact PSP texture sampler (softraster sample()): coordinates truncate to
// 1/16 texel; nearest = floor(coord/16); linear = 4-bit horizontal then
// vertical lerp with truncating shifts; repeat wraps with (n-1)&511; clamp to
// [0,min(n,512)-1].
ivec4 sampleTex(sampler2D tex, int w, int h, float u, float v) {
    bool linear = u_sampler.x != 0u;
    bool clampU = u_sampler.z != 0u;
    bool clampV = u_sampler.w != 0u;
    float fu = u * float(w) * 16.0;
    float fv = v * float(h) * 16.0;
    int su = -2147483647 - 1;
    int sv = -2147483647 - 1;
    if (fu > -2147483648.0 && fu < 2147483647.0) su = int(fu);
    if (fv > -2147483648.0 && fv < 2147483647.0) sv = int(fv);
    if (w <= 0 || h <= 0) return ivec4(0);
    if (!linear) {
        int ix = wrapCoord(div16(su), w, clampU);
        int iy = wrapCoord(div16(sv), h, clampV);
        return expandBytes(texelFetch(tex, ivec2(ix, iy), 0));
    }
    int bu = su - 8;
    int bv = sv - 8;
    int qu = div16(bu);
    int qv = div16(bv);
    int tfu = bu - qu * 16;
    int tfv = bv - qv * 16;
    int xa = wrapCoord(qu, w, clampU);
    int xb = wrapCoord(qu + 1, w, clampU);
    int ya = wrapCoord(qv, h, clampV);
    int yb = wrapCoord(qv + 1, h, clampV);
    ivec4 c00 = expandBytes(texelFetch(tex, ivec2(xa, ya), 0));
    ivec4 c10 = expandBytes(texelFetch(tex, ivec2(xb, ya), 0));
    ivec4 c01 = expandBytes(texelFetch(tex, ivec2(xa, yb), 0));
    ivec4 c11 = expandBytes(texelFetch(tex, ivec2(xb, yb), 0));
    ivec4 outv = ivec4(0);
    for (int i = 0; i < 4; ++i) {
        int top = (ch(c00, i) * (16 - tfu) + ch(c10, i) * tfu) / 16;
        int bot = (ch(c01, i) * (16 - tfu) + ch(c11, i) * tfu) / 16;
        setCh(outv, i, (top * (16 - tfv) + bot * tfv) / 16);
    }
    return outv;
}

int ditherAt(int x, int y) {
    int idx = (y & 3) * 4 + (x & 3);
    return u_dither[idx / 4][idx % 4];
}

// Packed framebuffer emulation (softraster read_pixel/write_pixel*). The GPU
// target stores the expanded RGBA8888 bytes of the PSP framebuffer; packRaw
// recovers the exact 16-bit stored word so bit-level mask protection matches.
int packRaw(ivec4 c, int fmt) {
    if (fmt == 0) return (c.r >> 3) | ((c.g >> 2) << 5) | ((c.b >> 3) << 11);
    if (fmt == 1) return (c.r >> 3) | ((c.g >> 3) << 5) | ((c.b >> 3) << 10) | ((c.a >> 7) << 15);
    return ((c.r >> 4) | ((c.g >> 4) << 4) | ((c.b >> 4) << 8) | ((c.a >> 4) << 12)) & 0xFFFF;
}

ivec4 expandRaw(int v, int fmt) {
    if (fmt == 0) {
        int r = v & 31;
        int g = (v >> 5) & 63;
        int b = (v >> 11) & 31;
        return ivec4((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2), 0);
    }
    if (fmt == 1) {
        int r = v & 31;
        int g = (v >> 5) & 31;
        int b = (v >> 10) & 31;
        return ivec4((r << 3) | (r >> 2), (g << 3) | (g >> 2), (b << 3) | (b >> 2),
                     ((v & 0x8000) != 0) ? 255 : 0);
    }
    int r = v & 15;
    int g = (v >> 4) & 15;
    int b = (v >> 8) & 15;
    int a = (v >> 12) & 15;
    return ivec4(r * 17, g * 17, b * 17, a * 17);
}

// softraster write_pixel(): replace channels selected by mask bits 0..3.
ivec4 writePixel(ivec4 dst, ivec4 rgba, int mask, int fmt) {
    if (fmt == 3) {
        ivec4 o = dst;
        for (int i = 0; i < 4; ++i)
            if ((mask & (1 << i)) != 0) setCh(o, i, ch(rgba, i));
        return o;
    }
    int oldv = packRaw(dst, fmt);
    int nv = packRaw(rgba, fmt);
    int keep = 0;
    if (fmt == 0) {
        if ((mask & 1) == 0) keep |= 0x001F;
        if ((mask & 2) == 0) keep |= 0x07E0;
        if ((mask & 4) == 0) keep |= 0xF800;
    } else if (fmt == 1) {
        if ((mask & 1) == 0) keep |= 0x001F;
        if ((mask & 2) == 0) keep |= 0x03E0;
        if ((mask & 4) == 0) keep |= 0x7C00;
        if ((mask & 8) == 0) keep |= 0x8000;
    } else {
        if ((mask & 1) == 0) keep |= 0x000F;
        if ((mask & 2) == 0) keep |= 0x00F0;
        if ((mask & 4) == 0) keep |= 0x0F00;
        if ((mask & 8) == 0) keep |= 0xF000;
    }
    int v = (oldv & keep) | (nv & (~keep & 0xFFFF));
    return expandRaw(v, fmt);
}

// softraster write_pixel_protect(): set bits in mask_rgb/mask_alpha protect
// destination bits (same bit layout as raw registers).
ivec4 writePixelProtect(ivec4 dst, ivec4 rgba, int mask_rgb, int mask_alpha, int fmt) {
    if (fmt == 3) {
        ivec4 o = dst;
        for (int i = 0; i < 4; ++i) {
            int prot = i < 3 ? ((mask_rgb >> (8 * i)) & 0xFF) : (mask_alpha & 0xFF);
            setCh(o, i, (ch(dst, i) & prot) | (ch(rgba, i) & (~prot & 0xFF)));
        }
        return o;
    }
    int mr = mask_rgb & 0xFF;
    int mg = (mask_rgb >> 8) & 0xFF;
    int mb = (mask_rgb >> 16) & 0xFF;
    int ma = mask_alpha & 0xFF;
    int oldv = packRaw(dst, fmt);
    int nv = packRaw(rgba, fmt);
    int keep = 0;
    if (fmt == 0) {
        keep = (mr >> 3) | ((mg >> 2) << 5) | ((mb >> 3) << 11);
    } else if (fmt == 1) {
        keep = (mr >> 3) | ((mg >> 3) << 5) | ((mb >> 3) << 10) | (((ma >> 7) & 1) << 15);
    } else {
        keep = (mr >> 4) | ((mg >> 4) << 4) | ((mb >> 4) << 8) | ((ma >> 4) << 12);
    }
    int v = (oldv & keep) | (nv & (~keep & 0xFFFF));
    return expandRaw(v, fmt);
}

int stencilOpValue(int op, int oldStencil, int refVal, int format) {
    switch (op) {
    case 1: return 0;
    case 2: return refVal;  // raw ref; stencil write mask is applied on store
    case 3: return (~oldStencil) & 255;
    case 4:
        if (format == 1) return 255;
        return min(oldStencil + (format == 2 ? 17 : 1), 255);
    case 5:
        if (format == 1) return 0;
        return max(oldStencil - (format == 2 ? 17 : 1), 0);
    default: return oldStencil;
    }
}

int blendFactor(int sel, bool isSrc, int i, ivec4 c, ivec4 d, int sa, int da) {
    int other = isSrc ? ch(d, i) : ch(c, i);
    switch (sel) {
    case 0: return other;
    case 1: return 255 - other;
    case 2: return sa;
    case 3: return 255 - sa;
    case 4: return da;
    case 5: return 255 - da;
    case 6: return 2 * sa;
    case 7: return 255 - 2 * sa;
    case 8: return 2 * da;
    case 9: return 255 - 2 * da;
    default: {
        ivec4 fix = isSrc ? u_fix_src : u_fix_dst;
        return ch(fix, i);
    }
    }
}

ivec4 writeStencil(ivec4 dst, int oldStencil, int value, int format) {
    int v = (oldStencil & ~int(u_stencil_ops.x)) | (value & int(u_stencil_ops.x));
    return writePixelProtect(dst, ivec4(dst.r, dst.g, dst.b, v), 0xFFFFFF, int(u_mask.y), format);
}

void main() {
    const int mode = int(u_mode.x);
    const int format = int(u_raster.x);
    const int scale = max(int(u_tex_size.z), 1);
    ivec2 pix = ivec2(gl_FragCoord.xy);
    int logicalX = int(floor(gl_FragCoord.x)) / scale;
    int logicalY = int(floor(gl_FragCoord.y)) / scale;

#ifdef FRAMEBUFFER_FETCH
    ivec4 dst = fetchDst();
    int dstDepth = int(fetchStageDepth() + 0.5);
#else
    ivec4 dst = fetchDst(pix);
    int dstDepth = int(fetchStageDepth(pix) + 0.5);
#endif

    if (mode == 2) {
        // SoftRaster::copy: texel-for-texel with full channel mask, no scissor.
        int i = logicalX - int(u_copy.z);
        int j = logicalY - int(u_copy.w);
        int cw = int(u_copy2.x);
        int chgt = int(u_copy2.y);
        if (i < 0 || j < 0 || i >= cw || j >= chgt) discard;
        int sx = int(u_copy.x) + i;
        int sy = int(u_copy2.z) != 0 ? int(u_copy.y) + chgt - 1 - j : int(u_copy.y) + j;
        int tw = int(u_tex_size.x);
        int th = int(u_tex_size.y);
        if (sx < 0 || sy < 0 || sx >= tw || sy >= th) discard;
        ivec4 texel = expandBytes(texelFetch(uTex, ivec2(sx, sy), 0));
        ivec4 result = writePixel(dst, texel, 15, format);
        if (result == dst) discard;
        out_color = vec4(result) / 255.0;
        out_depth = float(dstDepth);
        return;
    }

    if (mode == 1) {
        int mask = int(u_mode.y);
        ivec4 result = mask != 0 ? writePixel(dst, u_clear_rgba, mask, format) : dst;
        int resultDepth = (int(u_depth.y) != 0) ? int(u_depth_range.z) : dstDepth;
        if (result == dst && resultDepth == dstDepth) discard;
        out_color = vec4(result) / 255.0;
        out_depth = float(resultDepth);
        return;
    }

    int z16 = clamp(int(floor(gl_FragCoord.z * 65535.0 + 0.5)), 0, 65535);

    if (mode == 3) {
        // GE clear-mode draw: no tests/texture/blend/logic/dither; colour and
        // alpha from the vertex, protected by raw MASKRGB/MASKALPHA; depth if
        // depth_write_enable.
        ivec4 c = ivec4(to8Norm(v_color.r), to8Norm(v_color.g), to8Norm(v_color.b), to8Norm(v_color.a));
        ivec4 result = writePixelProtect(dst, c, int(u_mask.x), int(u_mask.y), format);
        int resultDepth = (int(u_depth.y) != 0) ? z16 : dstDepth;
        if (result == dst && resultDepth == dstDepth) discard;
        out_color = vec4(result) / 255.0;
        out_depth = float(resultDepth);
        return;
    }

    // Depth range test (MINZ/MAXZ), integer 16-bit form as softraster.
    if (z16 < u_depth_range.x || z16 > u_depth_range.y) discard;

    ivec4 c = ivec4(to8Norm(v_color.r), to8Norm(v_color.g), to8Norm(v_color.b), to8Norm(v_color.a));

    // Texture function.
    if (u_tex.x != 0u) {
        vec2 uv = v_uvq.z != 0.0 ? v_uvq.xy / v_uvq.z : vec2(0.0);
        ivec4 tc = sampleTex(uTex, int(u_tex_size.x), int(u_tex_size.y), uv.x, uv.y);
        int mul = u_tex.w != 0u ? 2 : 1;
        int div = u_tex.w != 0u ? 128 : 256;
        bool useAlpha = u_tex.z != 0u;
        int pa = c.a;
        int ma = useAlpha ? ((pa + 1) * tc.a) / 256 : pa;
        int tf = int(u_tex.y);
        for (int i = 0; i < 3; ++i) {
            int p = ch(c, i);
            int tx = ch(tc, i);
            int env = ch(u_tex_env, i);
            int nv;
            if (tf == 0) nv = ((p + 1) * tx * mul) / 256;
            else if (tf == 1) nv = useAlpha ? (((p + 1) * (255 - tc.a) + (tx + 1) * tc.a) / div) : (tx * mul);
            else if (tf == 2) nv = ((255 - tx) * p + tx * env + 255) / div;
            else if (tf == 3) nv = tx * mul;
            else nv = (p + tx) * mul;
            setCh(c, i, clamp255(nv));
        }
        int texAlpha = (tf == 1) ? pa : (tf == 3 ? (useAlpha ? tc.a : pa) : ma);
        c.a = texAlpha;
    }

    if (int(u_alpha.x) != 0u) {
        if (!compareOp(int(u_alpha.y), c.a & int(u_alpha.w), int(u_alpha.z) & int(u_alpha.w))) discard;
    }
    if ((u_mode.z & 1u) != 0u) {
        int fg = 0;
        if (v_fog > 0.0) fg = int(min(floor(v_fog * 256.0), 255.0));
        for (int i = 0; i < 3; ++i) {
            int vv = (ch(c, i) * fg + ch(u_fog_color, i) * (255 - fg) + 255) / 256;
            setCh(c, i, vv);
        }
    }
    if (int(u_color_test.x) != 0u && int(u_color_test.y) != 1) {
        int m = int(u_color_test.w) & 0xFFFFFF;
        int src = (c.r | (c.g << 8) | (c.b << 16)) & m;
        int ref = int(u_color_test.z) & m;
        int f = int(u_color_test.y);
        if (f == 0 || (f == 2 && src != ref) || (f == 3 && src == ref)) discard;
    }

    int oldStencil = (format == 0) ? 0 : dst.a;
    bool stencilTest = int(u_stencil.x) != 0u;
    bool depthTest = int(u_depth.x) != 0u;
    int dither = (u_raster.y != 0u) ? ditherAt(logicalX, logicalY) : 0;

    if (stencilTest &&
        !compareOp(int(u_stencil.y), int(u_stencil.z) & int(u_stencil.w), oldStencil & int(u_stencil.w))) {
        ivec4 result = writeStencil(dst, oldStencil, stencilOpValue(int(u_stencil_ops.y), oldStencil, int(u_stencil.z), format), format);
        if (result == dst) discard;
        out_color = vec4(result) / 255.0;
        out_depth = float(dstDepth);
        return;
    }
    if (depthTest && !compareOp(int(u_depth.z), z16, dstDepth)) {
        if (!stencilTest) discard;
        ivec4 result = writeStencil(dst, oldStencil, stencilOpValue(int(u_stencil_ops.z), oldStencil, int(u_stencil.z), format), format);
        if (result == dst) discard;
        out_color = vec4(result) / 255.0;
        out_depth = float(dstDepth);
        return;
    }

    int outAlpha = oldStencil;
    if (stencilTest) {
        int value = stencilOpValue(int(u_stencil_ops.w), oldStencil, int(u_stencil.z), format);
        outAlpha = (oldStencil & ~int(u_stencil_ops.x)) | (value & int(u_stencil_ops.x));
    }
    int resultDepth = (depthTest && int(u_depth.y) != 0u) ? z16 : dstDepth;

    int o[3] = {c.r, c.g, c.b};
    if (int(u_blend.x) != 0u && int(u_blend.y) <= 5) {
        int sa = c.a;
        int da = (format == 0) ? 0 : dst.a;
        int eq = int(u_blend.y);
        for (int i = 0; i < 3; ++i) {
            int sf = blendFactor(int(u_blend.z), true, i, c, dst, sa, da);
            int df = blendFactor(int(u_blend.w), false, i, c, dst, sa, da);
            int st = blendTerm(ch(c, i), sf);
            int dt = blendTerm(ch(dst, i), df);
            if (eq == 0) o[i] = st + dt;
            else if (eq == 1) o[i] = st - dt;
            else if (eq == 2) o[i] = dt - st;
            else if (eq == 3) o[i] = min(ch(c, i), ch(dst, i));
            else if (eq == 4) o[i] = max(ch(c, i), ch(dst, i));
            else o[i] = abs(ch(c, i) - ch(dst, i));
        }
    }
    for (int i = 0; i < 3; ++i) setCh(c, i, clamp255(o[i] + dither));
    if (int(u_raster.z) != 0u && int(u_raster.w) != 3) {
        for (int i = 0; i < 3; ++i)
            setCh(c, i, logicOp(int(u_raster.w), ch(c, i), ch(dst, i)));
    }
    c.a = outAlpha;

    ivec4 result = writePixelProtect(dst, c, int(u_mask.x), int(u_mask.y), format);
    if (result == dst && resultDepth == dstDepth) discard;
    out_color = vec4(result) / 255.0;
    out_depth = float(resultDepth);
}
