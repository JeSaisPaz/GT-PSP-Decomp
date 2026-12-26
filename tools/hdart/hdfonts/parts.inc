// Parts of the accented, Cyrillic and symbol glyphs.

template <class F> static void each(size_t from, F f, bool turn) {
    for (size_t i = from; i < t_g->c.size(); ++i) {
        Contour& c = t_g->c[i];
        f(c.s);
        for (auto& s : c.g) f(s.a), f(s.b), f(s.p);
        if (turn) c = reversed(c);
    }
}
static void moved(int ch, double dx, double dy) {
    size_t at = t_g->c.size();
    base(ch);
    each(at, [&](Pt& p) { p.x += dx, p.y += dy; }, false);
}
// Another letter mirrored left to right, or turned upside down, into this letter's box.
static void mirrored(int ch) {
    size_t at = t_g->c.size();
    double s = bl + box(ch).r;
    base(ch);
    each(at, [&](Pt& p) { p.x = s - p.x; }, true);
}
static void turned(int ch) {
    size_t at = t_g->c.size();
    double s = bl + box(ch).r, u = bb + box(ch).t;
    base(ch);
    each(at, [&](Pt& p) { p.x = s - p.x, p.y = u - p.y; }, false);
}
// What was drawn since `from` once more, mirrored about x = c.
static void twin(size_t from, double c) {
    size_t n = t_g->c.size();
    for (size_t i = from; i < n; ++i) { Contour k = t_g->c[i]; t_g->c.push_back(k); }
    each(n, [&](Pt& p) { p.x = 2 * c - p.x; }, true);
}

// Direction (degrees off the start) at the end of an even bend that leaves level and climbs dy over dx.
static double even(double dx, double dy) { return 2 * std::atan2(dy, dx) * 180 / M_PI; }

// Accents are the font's own spacing accents, set over the letter with their top at the letter's box.
static void mark(int ch, const char* n, double c = 1e9) {
    Box m = box(ch);
    moved(ch, P(string(n) + ".m", (c > 1e8 ? (bl + br) / 2 : c) - (m.l + m.r) / 2, 25), bt - m.t);
}
static void cedilla(const char* n) {
    Box m = box(0xB8);
    moved(0xB8, P(string(n) + ".m", (bl + br) / 2 - (m.l + m.r) / 2, 25), bb - m.b);
}
static void hat(double l, double r, double y0, double y1) { chevron(l, r, y0, y1, P("circ_w", 110), P("circ_a", 120), P("circ_in", 75), 0); }
static void caron(const char* n) {
    Box m = box(0x2C6);
    double w = m.r - m.l, x = P(string(n) + ".m", (bl + br - w) / 2, 25);
    hat(x, x + w, bt, bt - (m.t - m.b));
}
static void ringmark(const char* n) {
    double x = (bl + br) / 2 + P(string(n) + ".m", 0, 10), w = P("ring_w", 190), h = P("ring_h", 180), t = P("ring_t", 58);
    K k = arcs("arc_ringmark");
    ring(x - w / 2, x + w / 2, bt - h, bt, t, t, k, k);
}
// The breve of the Cyrillic letters, a little smaller than the spacing one.
static void short_mark(const char* n) {
    double c = (bl + br) / 2 + P(string(n) + ".m", 0, 25), w = P(string(n) + ".w", 320, 30), t = P("short_t", 62);
    pen({{c - w / 2 + t / 2, bt, 270, t}, {c, bt - P(string(n) + ".h", 133, 15) + t / 2, 0, t}, {c + w / 2 - t / 2, bt, 90, t}}, {arcs("arc_short", nullptr, .6, .6)});
}
static void istem() { Box i = box('i'); double v = LS("i"), c = (i.l + i.r) / 2 + P("i.dx", 0); rect(c - v / 2, c + v / 2, B, P("i_top", 580)); }

// Bar of width t from p to q, ends square to it.
static void bar(Pt p, Pt q, double t) {
    Pt d = q - p;
    Pt n = Pt{-d.y, d.x} * (t / 2 / len(d));
    poly({p + n, q + n, q - n, p - n});
}
// Angle pointing left (or right when l > r): open ends cut upright over e, blunt point of height f.
static void angle(double l, double r, double b, double t, double e, double f, double w, double up = 0) {
    double c = (b + t) / 2 + up, s = r > l ? 1 : -1;
    poly({{l, c - f / 2}, {l, c + f / 2}, {r, t}, {r, t - e}, {l + s * w, c}, {r, b + e}, {r, b}});
}
static void dot(double x, double y, double d) {
    double r = d / 2;
    Contour c{{x + r, y}, {}};
    double q = r * .5523;
    c.g.push_back({false, {x + r, y + q}, {x + q, y + r}, {x, y + r}});
    c.g.push_back({false, {x - q, y + r}, {x - r, y + q}, {x - r, y}});
    c.g.push_back({false, {x - r, y - q}, {x - q, y - r}, {x, y - r}});
    c.g.push_back({false, {x + q, y - r}, {x + r, y - q}, {x + r, y}});
    add(c);
}
static void wave(const char* n, double l, double r, double b, double t, double h) {
    string s = n;
    double x1 = l + (r - l) * P(s + ".x", .27), a = P(s + ".a", 65, 10), e = P(s + ".e", 60), c = (l + r) / 2, m = (b + t) / 2, w = e / 2 / std::sin(a * M_PI / 180), y = b + P(s + ".y", 10, 15);
    K k = arcs("arc_wave", nullptr, .6, .6);
    pen({{l + w, y, a, e, 1}, {x1, t - h / 2, 0, h}, {c, m, 360 - P(s + ".sa", 25, 6), P(s + ".sh", h, 10)}, {l + r - x1, b + h / 2, 0, h}, {r - w, b + t - y, a, e, 1}}, {k});
}

// Lower bowls of the hard and soft signs and their kin, capital and small.
static void soft_bowl(const char* n, double l, double r) {
    double t = P("soft_t", 467), x = r - P("soft_x", 200);
    K k = arcs("arc_soft", n);
    bowlcap(n, l, r, B, t, x, x, (B + t) / 2, k, k);
}
static void low_bowl(const char* n, double l, double r) {
    double t = P("soft_low_t", 357), x = r - P("soft_low_x", 150);
    K k = arcs("arc_softlow", n);
    cap2(P("soft_low_h", 90), P("soft_low_v", 105), l, r, B, t, x, x, (B + t) / 2, k, k);
}
// Left leg of El: straight from the top, then bending out to the corner of the box.
static void el(const char* n, double l, double v, double t, double y) {
    string s = n;
    double a = P(s + ".a", 245, 8);
    pen({{l + v / 2, t, 270, v}, {l + v / 2, P(s + ".y", y), 270, v}, {bl + v / 2 / std::sin((a - 180) * M_PI / 180), B, a, v, 1}}, {arcs("arc_leg2", nullptr, .5, .5)});
}
static void diagonal(const char* n, double v, double t) {
    string s = n;
    double a = P(s + ".a", 105), w = P(s + ".w", 125);
    rect(bl, bl + v, B, t), rect(br - v, br, B, t);
    strip(bl + a, B, br - a - w, t, w);
}
// Ka: the arm bends out of a short bar at the stem, the leg is straight.
static void kay(const char* n, double v, double h, double t, double yj, double xa, double xj) {
    string s = n;
    double y = P(s + ".yj", yj), w = P(s + ".w", 135);
    rect(bl, bl + v, B, t);
    pen({{bl + v - 20, y, 0, h}, {P(s + ".x0", bl + v + 60, 30), y, 0, h}, {P(s + ".xa", xa + 60), t, P(s + ".aa", 62, 8), P(s + ".wa", 115), 1}}, {arcs("arc_ka", nullptr, .55, .55)});
    strip(br - w, B, P(s + ".xj", xj), y, w);
}
static void zhe(const char* n, double v, double h, double t, double yj) {
    string s = n;
    double y = P(s + ".yj", yj), c = (bl + br) / 2 + P(s + ".dx", 0, 2), w = P(s + ".w", 130);
    rect(c - v / 2, c + v / 2, B, t);
    size_t at = t_g->c.size();
    pen({{P(s + ".xt", bl + 100), t, 360 - P(s + ".aa", 62, 8), P(s + ".wa", 110), 1}, {P(s + ".x0", c - v / 2 - 40, 30), y, 0, h}, {c, y, 0, h}}, {arcs("arc_ka", nullptr, .55, .55)});
    strip(bl, B, P(s + ".xj", bl + (c - bl) * .5), y, w);
    twin(at, c);
}
// U: the right arm runs through to the bottom left, the left one ends on it.
static void uarm(const char* n, double t, double b, double xb, double w0) {
    string s = n;
    double w = P(s + ".w", w0), u = P(s + ".wl", w0), x = P(s + ".xb", xb), m = P(s + ".m", -.64), k = P(s + ".wb", w0);
    Line a = through({x, b}, {br - w, t}), o{{bl, t}, {m, 1}}, i{{bl + u, t}, {m + P(s + ".tm", 0, .03), 1}};
    poly({{bl, t}, {bl + u, t}, meet(i, a), {br - w, t}, {br, t}, {x + k, b}, {x, b}, meet(o, a)});
}
// Che: the left arm bends into the bar that runs to the right stem.
static void hook(const char* n, double v, double h, double t, double y, double yb) {
    string s = n;
    rect(br - v, br, B, t);
    double x = P(s + ".x", bl + (br - bl) * .5), y1 = P(s + ".yb", yb) + h / 2, x2 = br - v + 35, up = P(s + ".up", 25, 10);
    pen({{bl + v / 2, t, 270, v}, {bl + v / 2, P(s + ".y", y), 270, v}, {x, y1, 0, h}, {x2, y1 + up, even(x2 - x, up), h, 2}}, {arcs("arc_che", n), arcs("arc_che", n), arcs("arc_chej", nullptr, .5, .5)});
}
static void shaa(const char* n, double v, double h, double t, double r) {
    double c = (bl + r) / 2 + P(string(n) + ".dx", 0, 2);
    rect(bl, bl + v, B, t), rect(c - v / 2, c + v / 2, B, t), rect(r - v, r, B, t);
    rect(bl + 40, r - 40, B, B + h);
}
static void dje() {
    double v = sv("ђ"), h = rh("ђ"), x = P("dje_x", 89);
    rect(x, x + v, B, bt), rect(bl, P("dje_r", 456), P("dje_y", 676) - P("dje_h", 90) / 2, P("dje_y", 676) + P("dje_h", 90) / 2);
    pen({{x + v - 35, P("dje_join", 440, 25), P("arch_ang", 45, 8), P("arch_thin", 75 * heavy, 12), 2}, {P("dje_xt", 420), P("dje_t", 560) - h / 2, 0, h}, {br - v / 2, P("dje_yc", 390), 270, v}, {br - v / 2, P("dje_yc", 390) - 20, 270, v}}, {arcs("arc_arch_l", nullptr, .6, .6), arcs("arc_arch_r", "ђ")});
}
// Small raised figures: r-l wide, their own weight.
static double sup_v() { return P("sup_v", 92); }
static double sup_h() { return P("sup_h", 72); }
static void sup1(double l, double r, double b, double t, double v) { rect(r - v, r, b, t), rect(l, r, t - P("sup1_bar", 80), t); }
static void sup2(double l, double r, double b, double t) {
    double v = sup_v(), h = sup_h(), H = t - b;
    K k = arcs("arc_sup");
    pen({{l + v / 2, b + H * P("sup2_yu", .66), 90, v}, {(l + r) / 2, t - h / 2, 0, h}, {r - v / 2, b + H * P("sup2_y", .72), 270, v}, {(l + r) / 2 + P("sup2_xm", 10, 20), b + H * P("sup2_ym", .47), 180 + P("sup2_a", 20, 8), P("sup2_s", 85)}, {l + v / 2, b, 270, v}}, {k, k, arcs("arc_supm", nullptr, .6, .6), arcs("arc_supm", nullptr, .6, .6)});
    rect(l + 20, r, b, b + h);
}
static void sup3(double l, double r, double b, double t) {
    double v = sup_v(), h = sup_h(), H = t - b, y = b + H * P("sup3_y", .52), x = (l + r) / 2, x0 = l + P("sup3_l", 105);
    K k = arcs("arc_sup"), q = arcs("arc_sup3", nullptr, .7, .7);
    pen({{l + v / 2, b + H * P("sup3_yu", .7), 90, v}, {x, t - h / 2, 0, h}, {r - P("sup3_r", 10) - v / 2, b + H * P("sup3_y1", .76), 270, v}, {x + 20, y, 180, h}, {x0, y, 180, h}}, {k, k, q});
    pen({{x0, y, 0, h}, {x + 20, y, 0, h}, {r - v / 2, b + H * P("sup3_y2", .27), 270, v}, {x, b + h / 2, 180, h}, {l + v / 2, b + H * P("sup3_yl", .3), 90, v}}, {q, q, k});
}
static void sup4(double l, double r, double b, double t, double in) {
    double v = sup_v(), h = sup_h(), x = r - in, y = b + P("sup4_y", 110), w = P("sup4_w", 105), xt = x - v - P("sup4_t", 25), y1 = y + P("sup4_yl", 35);
    rect(x - v, x, b, t), rect(l, r, y - h / 2, y + h / 2);
    Line a = through({l, y1}, {xt, t}), i{{l + w, y1}, a.d};
    poly({{l, y}, {l, y1}, {xt, t}, {x - v / 2, t}, {x - v / 2, i.p.y + i.d.y * (x - v / 2 - i.p.x) / i.d.x}, {xat(i, y), y}});
}
static void narrow_comma(double l, double r, double t) {
    double k = P("dcomma_k", .5, .08);
    Draw({l, t - P("dcomma_y", 125)}).line({l + P("dcomma_xi", 65), t - P("dcomma_y", 125)}).arc(270, {l, t - P("dcomma_t", 262)}, P("dcomma_ai", 215, 6), k, k)
        .line({l + P("dcomma_xe", 10), bb}).arc(P("dcomma_ao", 25, 6), {r, t - P("dcomma_y1", 130)}, 90, k, k).line({r, t}).line({l, t}).done();
}

// Another glyph turned by a quarter, d = 1 against the clock, about the middle of both boxes.
static void quarter(int ch, double d) {
    size_t at = t_g->c.size();
    Box b = box(ch);
    double x = (b.l + b.r) / 2, y = (b.t + b.b) / 2, cx = (bl + br) / 2, cy = (bt + bb) / 2;
    base(ch);
    each(at, [&](Pt& p) { p = {cx - d * (p.y - y), cy + d * (p.x - x)}; }, false);
}
// Five-pointed star in the box, shrunk to `scale` about its middle.
static void star(double scale, bool inside) {
    double c = (bl + br) / 2, r = (br - bl) / 2 / std::cos(M_PI / 10), y = bt - r;
    Contour k;
    for (int i = 0; i < 10; ++i) {
        double a = M_PI / 2 + i * M_PI / 5, q = scale * r * (i % 2 ? std::sin(M_PI / 10) / std::cos(M_PI / 5) : 1);
        Pt p{c + q * std::cos(a), y + q * std::sin(a)};
        if (i) k.g.push_back({true, {}, {}, p}); else k.s = p;
    }
    t_g->c.push_back(inside == (area(k) > 0) ? reversed(k) : k);
}
static void circle() { double t = P("circle_t", 50); K k = arcs("arc_round", nullptr, .552, .552); ring(bl, br, bb, bt, t, t, k, k); }
static void circled_p(const char* n, double y0) {
    string s = n;
    double v = P(s + ".v", 115), h = P(s + ".h", 95), l = P(s + ".l", 250), t = P("circled_t", 670), y = P(s + ".y", y0), r = P(s + ".r", 730), x = P(s + ".x", 560);
    K k = arcs("arc_circled", nullptr, .75, .75);
    rect(l, l + v, P("circled_b", 90), t);
    cap2(h, v, l + 40, r, y, t, x, x, (y + t) / 2, k, k);
}
