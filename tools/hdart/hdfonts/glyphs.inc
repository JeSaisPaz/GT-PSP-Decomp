// The letters. Outer limits are the font's own metrics (bl, br, bt, bb: left, right, top, bottom of the
// letter's box); the rest are parameters. Shared names (no dot) belong to the whole font, "A.x" to one letter.

// Heights of the font: capitals, base line, small letters, round capitals, descender, round small letters.
static double T, B, X, OT, OB, D, XO;
static double heavy = 1;  // stems of the bold font over those of the regular one, for thin joints
static void heights() {
    if (box('I').r - box('I').l > 150) heavy = 1.6;
    T = box('H').t, B = box('H').b, X = box('x').t, OT = box('O').t, OB = box('O').b, D = box('p').b, XO = box('e').t;
}

// Stem, bar and round weights of the font. A letter may differ by what a drawn font differs (its own
// offset is pulled to 0 with a spread of 3 units = 1/18 px).
static double weight(const char* n, double v, const char* own) {
    double w = P(n, v);
    return own ? w + P(string(own) + "." + n, 0, 3) : w;
}
#define W(fn, name, v) static double fn(const char* own = nullptr) { return weight(name, v, own); }
W(SV, "cap_stem", 118)
W(SH, "cap_bar", 104)
W(RV, "cap_round_v", 120)
W(RH, "cap_round_h", 104)
W(sv, "low_stem", 111)
W(sh, "low_bar", 98)
W(rv, "low_round_v", 110)
W(rh, "low_round_h", 98)
W(DV, "dig_round_v", 116)
W(DH, "dig_round_h", 100)
W(DB, "dig_bar", 104)
W(LS, "lone_stem", 113)
#undef W

// Arc fullness (handle length over the corner's length), shared by a family; a letter's own offset is
// pulled to 0.
static K arcs(const string& n, const char* own = nullptr, double o = .78, double i = .8) {
    auto one = [&](const char* e, double v) {
        double k = P(n + e, v, .15);
        return own ? k + P(string(own) + "." + n + e, 0, .04) : k;
    };
    return {one(".oh", o), one(".ov", o), one(".ih", i), one(".iv", i)};
}
static K Kcap(const char* own) { return arcs("arc_cap", own); }
static K Kend(const char* own) { return arcs("arc_cap_end", own); }
static K Klow(const char* own) { return arcs("arc_low", own); }
static K Klend(const char* own) { return arcs("arc_low_end", own); }
static K Kdig(const char* own) { return arcs("arc_dig", own); }
static K Kbowl(const char* own) { return arcs("arc_bowl", own, .7, .7); }

static void ring(double l, double r, double b, double t, double v, double h, K kt, K kb, double dy = 0) {
    double cx = (l + r) / 2, cy = (b + t) / 2 + dy;
    pen({{r - v / 2, cy, 90, v}, {cx, t - h / 2, 180, h}, {l + v / 2, cy, 270, v}, {cx, b + h / 2, 0, h}}, {kt, kt, kb, kb}, true);
}
// Two legs meeting in a flat point: feet at y0 from l to r, w wide; flat point of width a at y1; the inner
// edges meet yi before the point.
static void chevron(double l, double r, double y0, double y1, double w, double a, double yi, double dx) {
    double c = (l + r) / 2 + dx, s = y1 > y0 ? 1 : -1;
    poly({{l, y0}, {c - a / 2, y1}, {c + a / 2, y1}, {r, y0}, {r - w, y0}, {c, y1 - s * yi}, {l + w, y0}});
}
// Bowl between the bars at t and b, extreme right r. kt, kb: arcs above and below the extreme.
static void cap2(double h, double v, double l, double r, double b, double t, double xt, double xb, double yc, K kt, K kb) {
    pen({{l, t - h / 2, 0, h}, {xt, t - h / 2, 0, h}, {r - v / 2, yc, 270, v}, {xb, b + h / 2, 180, h}, {l, b + h / 2, 180, h}}, {kt, kt, kb, kb});
}
static void bowlcap(const char* n, double l, double r, double b, double t, double xt, double xb, double yc, K kt, K kb) {
    cap2(SH(n), RV(n), l, r, b, t, xt, xb, yc, kt, kb);
}
static void zed(const char* n, double lt, double rt, double lb, double rb, double top, double h, double m0) {
    string s = n;
    double m = P(s + ".slope", m0), yr = top - P(s + ".cr", 60), yl = B + P(s + ".cl", 125);
    Line dl{{lb, yl}, {m, 1}}, dr{{rt, yr}, {m, 1}};
    poly({{lb, B}, {rb, B}, {rb, B + h}, {xat(dr, B + h), B + h}, {rt, yr}, {rt, top}, {lt, top}, {lt, top - h}, {xat(dl, top - h), top - h}, {lb, yl}});
}
// Arch from the right edge x of a stem over to a right stem ending at r.
static void arch(const char* n, double x, double r, double t, double foot) {
    double h = rh(n), v = sv(n), y = P("arch_y", 440, 30), xt = (x + r) / 2 + P("arch_dx", 0, 15);
    pen({{x - 35, P("arch_join", 460, 25) + P(string(n) + ".join", 0, 15), P("arch_ang", 45, 8), P("arch_thin", 75 * heavy, 12), 2}, {xt, t - h / 2, 0, h}, {r - v / 2, y, 270, v}, {r - v / 2, foot, 270, v}},
        {arcs("arc_arch_l", n, .6, .6), arcs("arc_arch_r", n)});
}
// Bowl to the right of a stem whose right edge is x; mir mirrors it for d and q.
static void bowl(const char* n, double x, double r, double b, double t, bool mir) {
    double h = rh(n), v = rv(n), yc = (b + t) / 2 + P("bowl_yc", 0, 20), xt = (x + r) / 2 + P("bowl_top", -10, 20), xb = (x + r) / 2 + P("bowl_bot", -10, 20);
    double y0 = P("bowl_join_t", 460, 25), a = P("bowl_ang_t", 52, 10), th = P("bowl_thin", 75 * heavy, 12), y1 = P("bowl_join_b", 105, 25), a1 = P("bowl_ang_b", 52, 10);
    size_t at = t_g->c.size();
    pen({{x - 35, y0, a, th, 2}, {xt, t - h / 2, 0, h}, {r - v / 2, yc, 270, v}, {xb, b + h / 2, 180, h}, {x - 35, y1, 180 - a1, th, 2}},
        {arcs("arc_arch_l", nullptr, .6, .6), Kbowl(n), Kbowl(n), arcs("arc_bowl_l", nullptr, .6, .6)});
    if (!mir) return;
    auto f = [&](Pt& p) { p.x = -p.x; };
    Contour& c = t_g->c[at];
    f(c.s);
    for (auto& s : c.g) f(s.a), f(s.b), f(s.p);
    c = reversed(c);
}

static void comma(double l, double r, double t) {
    double y0 = P("comma_y", -2, 4), k0 = P("comma_ki", .55, .06), k1 = P("comma_ko", .55, .06);
    Draw({l, y0}).line({l - 48 + P("comma_xi", 112, 6), y0}).arc(270, {l, P("comma_t", -143, 5)}, P("comma_ai", 220, 6), k0, k0)
        .line({l + P("comma_xe", 15, 5), bb}).arc(P("comma_ao", 25, 6), {r, P("comma_y1", 0, 15)}, 90, k1, k1).line({r, t}).line({l, t}).done();
}

#include "parts.inc"

extern const std::map<int, std::function<void()>> kGlyphs;

const std::map<int, std::function<void()>> kGlyphs = {
{'I', [] { rect(bl, br, B, T); }},
{'H', [] { double y = P("H.y", 401), h = SH("H"), v = SV("H"); rect(bl, bl + v, B, T); rect(br - v, br, B, T); rect(bl + 40, br - 40, y - h / 2, y + h / 2); }},
{'E', [] { double y = P("E.y", 396), h = SH("E"); rect(bl, bl + SV("E"), B, T); rect(bl + 40, P("E.top", 707), T - h - P("E.th", 0, 3), T); rect(bl + 40, P("E.mid", 655), y - h / 2, y + h / 2); rect(bl + 40, br, B, B + h); }},
{'F', [] { double y = P("F.y", 370), h = SH("F"); rect(bl, bl + SV("F"), B, T); rect(bl + 40, br, T - h, T); rect(bl + 40, P("F.mid", 655), y - h / 2, y + h / 2); }},
{'L', [] { rect(bl, bl + SV("L"), B, T); rect(bl + 40, br, B, B + SH("L")); }},
{'T', [] { rect(bl, br, T - SH("T"), T); rect((bl + br) / 2 - SV("T") / 2, (bl + br) / 2 + SV("T") / 2, B, T - 20); }},
{'A', [] {
    double a = P("A.flat", 145), w = P("A.w", 125), y = P("A.y", 210), h = SH("A");
    chevron(bl, br, B, T, w, a, P("A.in", 130), P("A.dx", 0, 2));
    double m = ((bl + br) / 2 - a / 2 - bl) / (T - B), xl = bl + w / 2 + m * (y - B);
    rect(xl, bl + br - xl, y - h / 2, y + h / 2);
}},
{'V', [] { chevron(bl, br, T, B, P("V.w", 125), P("V.flat", 130), P("V.in", 130), P("V.dx", 0, 2)); }},
{'W', [] {
    double w = P("W.w", 120), a = P("W.flat", 125), a2 = P("W.top", 150), b = P("W.b", 290), c = (bl + br) / 2, l = bl, t = T;
    Pt i1{b + P("W.ix", 5), B + P("W.iy", 130)}, i2{c, t - P("W.top_in", 130)};
    auto m = [&](Pt p) { return Pt{2 * c - p.x, p.y}; };
    poly({{l, t}, {b - a / 2, B}, {b + a / 2, B}, i2, m({b + a / 2, B}), m({b - a / 2, B}), m({l, t}), m({l + w, t}), m(i1), {c + a2 / 2, t}, {c - a2 / 2, t}, i1, {l + w, t}});
}},
{'M', [] {
    // stems and diagonals with parallel edges; both give way a little over the last stretch before they meet
    double v = SV("M"), l = bl, r = br, c = (bl + br) / 2, xt = P("M.x", 262), a = P("M.flat", 130) / 2, yi = B + P("M.in", 125);
    double ys = P("M.ys", 670), h = P("M.trap", 200, 30), ts = P("trap_stem", 7, 3), q = P("trap_flat", 12, 4), m = (c - xt) / (T - yi);
    auto lo = [&](double y) { return c - a - m * (y - B); };
    double x1 = l + v, x2 = x1 - ts, x3 = x2 + q, yk = ys - h;
    auto o = [&](double x, double y) { return Pt{2 * c - x, y}; };
    Draw({l, B}).line({l, T}).line({xt, T}).line({c, yi}).line({2 * c - xt, T}).line({r, T}).line({r, B}).line(o(x1, B)).line(o(x1, yk)).bend({0, 1}, o(x2, ys)).line(o(x3, ys))
        .unbend(o(lo(yk), yk), {-m, -1}).line({c + a, B}).line({c - a, B}).line({lo(yk), yk}).bend({-m, 1}, {x3, ys}).line({x2, ys}).unbend({x1, yk}, {0, -1}).line({x1, B}).done();
}},
{'N', [] {
    // point-symmetric; joints as in M
    double v = SV("N"), l = bl, r = br, xt = P("N.x", 252), m = P("N.slope", .655), ys = P("N.ys", 670), h = P("N.trap", 135, 30), ts = P("trap_stem", 7, 3), q = P("trap_flat", 12, 4);
    double x1 = l + v, x2 = x1 - ts, x3 = x2 + q, yk = ys - h, lo = l + r - xt - m * (yk - B);
    auto o = [&](double x, double y) { return Pt{l + r - x, T + B - y}; };
    Draw({l, B}).line({l, T}).line({xt, T}).line(o(lo, yk)).bend({m, -1}, o(x3, ys)).line(o(x2, ys)).unbend(o(x1, yk), {0, 1}).line(o(x1, B)).line({r, T}).line({r, B})
        .line(o(xt, T)).line({lo, yk}).bend({-m, 1}, {x3, ys}).line({x2, ys}).unbend({x1, yk}, {0, -1}).line({x1, B}).done();
}},
{'K', [] {
    double v = SV("K"), l = bl, r = br, t = T, xs = l + v - 15;
    rect(l, l + v, B, T);
    // arm from the top right into the stem, leg out of it; the arm ends on the leg's left edge
    double wa = P("K.wa", 152), xa = P("K.xa", 708), ma = P("K.ma", 1.05), wl = P("K.wl", 152), ml = P("K.ml", -1);
    Line au{{xa - wa, t}, {ma, 1}}, ad{{xa, t}, {ma + P("K.ta", 0, .03), 1}}, lu{{r, B}, {ml, 1}}, ld{{r - wl, B}, {ml + P("K.tl", 0, .03), 1}};
    Line s{{xs, 0}, {0, 1}};
    Pt p = meet(au, s), q = meet(ld, s);
    if (q.y > p.y) p = q = meet(au, ld);
    poly({p, {xa - wa, t}, {xa, t}, meet(ad, lu), {r, B}, {r - wl, B}, q});
}},
{'X', [] {
    // four straight arms between the notches of the crossing
    double l = bl, r = br, t = T, w = P("X.w", 140), u = P("X.wt", 140), tl = P("X.tl", 50), tr = P("X.tr", 628), y = P("X.yc", 395), d = P("X.half", 75), c = P("X.xc", 412);
    poly({{tl, t}, {tl + u, t}, {c + P("X.top_x", 0, 10), y + P("X.top_y", 90)}, {tr, t}, {tr + u, t}, {c + d, y}, {r, B}, {r - w, B}, {c + P("X.bot_x", 0, 10), y - P("X.bot_y", 90)}, {l + w, B}, {l, B}, {c - d, y}});
}},
{'Y', [] {
    double y = P("Y.y", 330), c = (bl + br) / 2 + P("Y.dx", 0, 2), v = SV("Y"), w = P("Y.w", 135);
    poly({{bl, T}, {bl + w, T}, {c, y + P("Y.in", 80)}, {br - w, T}, {br, T}, {c + v / 2, y}, {c + v / 2, B}, {c - v / 2, B}, {c - v / 2, y}});
}},
{'Z', [] { zed("Z", P("Z.l", 66), P("Z.r", 700), bl, br, T, SH("Z"), .95); }},
{'O', [] { ring(bl, br, OB, OT, RV("O"), RH("O"), Kcap("O"), Kcap("O")); }},
{'Q', [] { ring(bl, br, OB, OT, RV("Q"), RH("Q"), Kcap("Q"), Kcap("Q")); strip(P("Q.x", 655), bb, P("Q.xt", 370), P("Q.yt", 233), P("Q.w", 140)); }},
{'C', [] {
    double v = RV("C"), h = RH("C"), x = P("C.x", 440);
    pen({{br - v / 2, P("C.yu", 552), 90, v}, {x, OT - h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 270, v}, {x, OB + h / 2, 0, h}, {br - v / 2, P("C.yl", 292), 90, v}}, {Kend("C"), Kcap("C"), Kcap("C"), Kend("C")});
}},
{'G', [] {
    double v = RV("G"), h = RH("G"), x = P("G.x", 440), y = P("G.y", 409);
    pen({{br - v / 2, y, 270, v}, {br - v / 2, P("G.yr", 330), 270, v}, {x, OB + h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 90, v}, {x, OT - h / 2, 0, h}, {P("G.r", 806) - v / 2, P("G.yu", 505), 270, v}},
        {Kend("G"), Kend("G"), Kcap("G"), Kcap("G"), Kend("G")});
    rect(P("G.bar", 448), br, y - SH("G"), y);
}},
{'D', [] { K k = arcs("arc_D"); double x = P("D.x", 480); rect(bl, bl + SV("D"), B, T); bowlcap("D", bl + 40, br, B, T, x, x, (bt + bb) / 2, k, k); }},
{'P', [] { K k = arcs("arc_P", "P"); double b = P("P.y", 290), x = P("P.x", 560); rect(bl, bl + SV("P"), B, T); bowlcap("P", bl + 40, br, b, T, x, x, (b + T) / 2, k, k); }},
{'R', [] {
    double b = P("R.y", 312), x = P("R.x", 560), w = P("R.w", 125), a = P("R.a1", -78, 4);
    K k = arcs("arc_P", "R");
    rect(bl, bl + SV("R"), B, T);
    bowlcap("R", bl + 40, P("R.r", 765), b, T, x, P("R.xw", 540, 30), (b + T) / 2 + P("R.yc", 0, 20), k, arcs("arc_waist", "R", .6, .6));
    pen({{P("R.x0", 560, 20), b + SH("R") / 2, P("R.a0", -20, 10), SH("R")}, {br - w / 2 / std::sin(-a * M_PI / 180), B, a, w, 1}}, {arcs("arc_leg", nullptr, .6, .6)});
}},
{'B', [] {
    double y = P("B.y", 395), h = SH("B"), u = P("B.xu", 560), d = P("B.xl", 570);
    K o = arcs("arc_B", "B"), w = arcs("arc_waist", "B", .6, .6);
    rect(bl, bl + SV("B"), B, T);
    bowlcap("B", bl + 40, P("B.r", 740), y - h / 2, T, u, P("B.xuw", 540, 40), (y + T) / 2 + P("B.yu", 0, 40), o, w);
    bowlcap("B", bl + 40, br, B, y + h / 2, P("B.xlw", 550, 40), d, (B + y) / 2 + P("B.yl", 0, 40), w, o);
}},
{'U', [] {
    double v = SV("U"), h = RH("U"), y = P("U.y", 300), v2 = v + P("U.right", 0, 3), l = bl + v / 2, r = br - v2 / 2;
    pen({{l, T, 270, v}, {l, y, 270, v}, {(bl + br) / 2 + P("U.x", 0, 10), bb + h / 2, 0, h}, {r, y, 90, v2}, {r, T, 90, v2}}, {arcs("arc_U", "U")});
}},
{'J', [] {
    double v = SV("J"), h = RH("J"), x = P("J.x", 330), r = br - v / 2;
    pen({{r, T, 270, v}, {r, P("J.y", 270), 270, v}, {x, bb + h / 2, 180, h}, {bl + v / 2, P("J.yl", 292), 90, v}}, {arcs("arc_U", "J"), arcs("arc_U", "J"), Kend("J")});
}},
{'S', [] {
    double v = RV("S"), h = RH("S"), s = P("S.spine", 108), x = P("S.xt", 395), x2 = P("S.xb", 400);
    pen({{P("S.r", 725) - v / 2, P("S.yu", 545), 90, v}, {x, bt - h / 2, 180, h}, {P("S.l", 48) + v / 2, P("S.y1", 590), 270, v},
         {P("S.xm", 400, 25), P("S.ym", 400), 360 - P("S.ang", 8), s}, {br - v / 2, P("S.y2", 200), 270, v}, {x2, bb + h / 2, 180, h}, {bl + v / 2, P("S.yl", 235), 90, v}},
        {Kend("S"), arcs("arc_S", "S"), arcs("arc_spine", "S", .6, .6), arcs("arc_spine", "S", .6, .6), arcs("arc_S", "S"), Kend("S")});
}},

{'l', [] { rect(bl, bl + LS("l"), B, bt); }},
{'i', [] { double v = LS("i"); rect(bl, br, P("dot_y", 662), T); rect((bl + br) / 2 + P("i.dx", 0) - v / 2, (bl + br) / 2 + P("i.dx", 0) + v / 2, B, P("i_top", 580)); }},
{'j', [] {
    double v = LS("j"), h = rh("j"), r = P("j.x", 210);
    rect(br - (box('i').r - box('i').l), br, P("dot_y", 662), T);
    pen({{r, P("i_top", 580), 270, v}, {r, P("j.y", 30), 270, v}, {bl, bb + h / 2, 180 + P("j.ang", 0), h, 2}}, {arcs("arc_hook", "j")});
}},
{'n', [] { double v = sv("n"); rect(bl, bl + v, B, X + 3); arch("n", bl + v, br, bt, B); }},
{'h', [] { double v = sv("h"); rect(bl, bl + v, B, bt); arch("h", bl + v, br, box('n').t, B); }},
{'m', [] { double c = (bl + br) / 2, v = sv("m"); rect(bl, bl + v, B, X + 3); arch("m", bl + v, c + v / 2, bt, B); arch("m", c + v / 2, br, P("m.t2", 598), B); }},
{'r', [] {
    double h = rh("r"), v = sv("r");
    rect(bl, bl + v, B, X);
    pen({{bl + v - 35, P("r.join", 440, 25), P("arch_ang", 45, 8), P("arch_thin", 75 * heavy, 12), 2}, {P("r.x", 430, 25), bt - h / 2, 0, h}, {br, bt - h / 2, 0, h}}, {arcs("arc_r", nullptr, .6, .6)});
}},
{'u', [] {
    double v = sv("u"), h = rh("u"), l = bl, r = br, x = r - v;
    rect(x, r, B, X);
    pen({{l + v / 2, X, 270, v}, {l + v / 2, P("u.y", 125, 30), 270, v}, {(l + x) / 2 + P("u.bot", 0, 15), bb + h / 2, 0, h}, {x + 35, P("u.join", 110, 25), P("arch_ang", 45, 8), P("arch_thin", 75 * heavy, 12), 2}}, {arcs("arc_arch_r", "u"), arcs("arc_arch_r", "u"), arcs("arc_arch_l", "u", .6, .6)});
}},
{'o', [] { ring(bl, br, OB, bt, rv("o"), rh("o"), Klow("o"), Klow("o")); }},
{'b', [] { double v = sv("b"); rect(bl, bl + v, B, bt); bowl("b", bl + v, br, bb, XO, false); }},
{'p', [] { double v = sv("p"); rect(bl, bl + v, D, X); bowl("p", bl + v, br, P("p.b", -26), bt, false); }},
{'d', [] { double v = sv("d"); rect(br - v, br, B, bt); bowl("d", -br + v, -bl, bb, XO, true); }},
{'q', [] { double v = sv("q"); rect(br - v, br, D, X); bowl("q", -br + v, -bl, P("p.b", -26), bt, true); }},
{'c', [] {
    double v = rv("c"), h = rh("c"), x = P("c.x", 350);
    pen({{P("c.r", 632) - v / 2, P("c.yu", 415), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 270, v}, {x, bb + h / 2, 0, h}, {br - v / 2, P("c.yl", 215), 90, v}}, {Klend("c"), Klow("c"), Klow("c"), Klend("c")});
}},
{'e', [] {
    double v = rv("e"), h = rh("e"), x = P("e.x", 345), y0 = P("e.y0", 260);
    pen({{br - v / 2, y0, 90, v}, {br - v / 2, P("e.y1", 300, 25), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, (bt + bb) / 2, 270, v}, {x, bb + h / 2, 0, h}, {P("e.r", 645) - v / 2, P("e.yl", 195), 90, v}}, {Klend("e"), arcs("arc_low_end2"), Klow("e"), Klow("e"), Klend("e")});
    rect(bl + 53, br - 7, y0, y0 + P("e.bar", 88));
}},
{'a', [] {
    double v = sv("a"), h = rh("a"), r = P("a.stem", 612), x = r - v / 2, xb = P("a.xb", 290), fa = P("a.fa", -68, 4), fw = v * std::sin(-fa * M_PI / 180);
    pen({{P("a.lt", 65) + v / 2, P("a.yt", 402), 90, v}, {P("a.x", 335), bt - h / 2, 0, h}, {x, P("a.ys", 420), 270, v}, {x, B + 2 * (br - r) * std::tan(-fa * M_PI / 180), 270, v}, {br - v / 2, B, fa, fw, 1}}, {Klend("a"), arcs("arc_a"), arcs("arc_a"), arcs("arc_foot", nullptr, .5, .5)});
    pen({{x, P("a.yj", 330), 180 + P("a.aj", 5), P("a.h", 90)}, {bl + v / 2, P("a.yb", 180), 270, v}, {xb, bb + h / 2, 0, h}, {x, P("a.ye", 100), P("a.ae", 35, 8), P("a.te", 80 * heavy, 12), 2}}, {arcs("arc_ab"), arcs("arc_ab"), arcs("arc_abj", nullptr, .6, .6)});
}},
{'f', [] {
    double v = sv("f"), h = rh("f"), x = P("f.x", 195), y = P("f.y", 530), b = sh("f");
    rect(bl, br, y - b / 2, y + b / 2);
    pen({{x, B, 90, v}, {x, P("f.y1", 640), 90, v}, {P("f.end", 370), bt - h / 2, 0, h, 2}}, {arcs("arc_hook", "f")});
}},
{'t', [] {
    double v = sv("t"), h = rh("t"), x = P("t.x", 212), y = P("t.y", 530), b = sh("t");
    rect(bl, P("t.r", 450), y - b / 2, y + b / 2);
    pen({{x, bt, 270, v}, {x, P("t.y1", 130), 270, v}, {br, bb + h / 2, 0, h, 2}}, {arcs("arc_hook", "t")});
}},
{'s', [] {
    double v = rv("s"), h = rh("s"), s = P("s.spine", 98), x = P("s.xt", 320), x2 = P("s.xb", 325);
    pen({{P("s.r", 580) - v / 2, P("s.yu", 410), 90, v}, {x, bt - h / 2, 180, h}, {P("s.l", 45) + v / 2, P("s.y1", 445), 270, v},
         {P("s.xm", 320, 25), P("s.ym", 300), 360 - P("s.ang", 8), s}, {br - v / 2, P("s.y2", 145), 270, v}, {x2, bb + h / 2, 180, h}, {bl + v / 2, P("s.yl", 185), 90, v}},
        {Klend("s"), arcs("arc_s", "s"), arcs("arc_spine", "s", .6, .6), arcs("arc_spine", "s", .6, .6), arcs("arc_s", "s"), Klend("s")});
}},
{'v', [] { chevron(bl, br, X, B, P("v.w", 120), P("v.flat", 125), P("v.in", 130), P("v.dx", 0, 2)); }},
{'w', [] {
    double w = P("w.w", 112), a = P("w.flat", 125), a2 = P("w.top", 150), b = P("w.b", 250), c = (bl + br) / 2, l = bl, t = X;
    Pt i1{b + P("w.ix", 5), B + P("w.iy", 130)}, i2{c, t - P("w.top_in", 130)};
    auto m = [&](Pt p) { return Pt{2 * c - p.x, p.y}; };
    poly({{l, t}, {b - a / 2, B}, {b + a / 2, B}, i2, m({b + a / 2, B}), m({b - a / 2, B}), m({l, t}), m({l + w, t}), m(i1), {c + a2 / 2, t}, {c - a2 / 2, t}, i1, {l + w, t}});
}},
{'x', [] {
    // four straight arms between the notches of the crossing
    double l = bl, r = br, t = X, w = P("x.w", 130), u = P("x.wt", 130), tl = P("x.tl", 42), tr = P("x.tr", 486), y = P("x.yc", 300), d = P("x.half", 75), c = P("x.xc", 328);
    poly({{tl, t}, {tl + u, t}, {c + P("x.top_x", 0, 10), y + P("x.top_y", 90)}, {tr, t}, {tr + u, t}, {c + d, y}, {r, B}, {r - w, B}, {c + P("x.bot_x", 0, 10), y - P("x.bot_y", 90)}, {l + w, B}, {l, B}, {c - d, y}});
}},
{'y', [] {
    // both arms straight, the right one runs on into the tail
    double w = P("y.w", 120), h = rh("y"), xe = bl + P("y.end", 8, 8), m = P("y.slope", .41), y1 = P("y.y1", 60), ang = 180 + std::atan2(1, m) * 180 / M_PI;
    Pt cr{P("y.cx", 325), P("y.cy", 150)}, j{P("y.jx", 275), P("y.jy", 25)};
    double k = P("y.ko", .6, .12), k2 = P("y.ki", .6, .12);
    Draw({bl, X}).line({bl + w, X}).line(cr).line({br - w, X}).line({br, X}).line({br - m * (X - y1), y1})
        .arc(ang, {P("y.xt", 110, 25), bb}, 180, k, k).line({xe, bb}).line({xe, bb + h}).line({P("y.xi", 110, 25), bb + h}).arc(0, j, ang - 180, k2, k2).done();
}},
{'z', [] { zed("z", P("z.l", 40), P("z.r", 556), bl, br, X, sh("z"), .95); }},
{'k', [] {
    double v = sv("k"), l = bl, r = br, t = X, xs = l + v - 15;
    rect(l, l + v, B, T);
    // arm from the top right into the stem, leg out of it; the arm ends on the leg's left edge
    double wa = P("k.wa", 142), xa = P("k.xa", 590), ma = P("k.ma", 1.05), wl = P("k.wl", 142), ml = P("k.ml", -1);
    Line au{{xa - wa, t}, {ma, 1}}, ad{{xa, t}, {ma + P("k.ta", 0, .03), 1}}, lu{{r, B}, {ml, 1}}, ld{{r - wl, B}, {ml + P("k.tl", 0, .03), 1}};
    Line s{{xs, 0}, {0, 1}};
    Pt p = meet(au, s), q = meet(ld, s);
    if (q.y > p.y) p = q = meet(au, ld);
    poly({p, {xa - wa, t}, {xa, t}, meet(ad, lu), {r, B}, {r - wl, B}, q});
}},
{'g', [] {
    double v = rv("g"), h = P("g.h", 92), l = P("g.l", 60), r = P("g.r", 610), b = P("g.b", 240);
    K k = arcs("arc_g");
    ring(l, r, b, P("g.t", 602), v, h, k, k);
    pen({{P("g.ex", 535, 15), P("g.ey", 525, 15), P("g.ea", 25, 8), P("g.et", 80 * heavy, 10)}, {br, bt - P("g.eh", 96) / 2, 0, P("g.eh", 96)}}, {arcs("arc_ear", nullptr, .5, .5)});
    // lower loop, and the link that leaves the bowl at the bottom left and runs into the loop's top
    double x1 = P("g.x1", 345, 20), yt = P("g.yt", 120), lean = P("g.lean", 3, 3), lv = P("g.lv", 105 * heavy, 8);
    pen({{P("g.lr", 665) - v / 2, P("g.lry", -20), 90, v}, {x1, yt, 180 - lean, h}, {bl + v / 2, P("g.lly", -20), 270, v}, {P("g.x2", 340), bb + h / 2, 0, h}}, {k, arcs("arc_gt", nullptr, .7, .7), k, k}, true);
    pen({{P("g.kx", 160, 12), b + 52, P("g.ka", 230, 8), P("g.kt", 100 * heavy, 10), 1}, {P("g.kl", 62) + lv / 2, P("g.kly", 190, 20), 270, lv}, {x1, yt, 360 - lean, h}}, {arcs("arc_gk", nullptr, .55, .55), arcs("arc_gk2", nullptr, .7, .7)});
}},

{'0', [] { ring(bl, br, bb, bt, DV("0"), DH("0"), Kdig("0"), Kdig("0")); }},
{'1', [] { double v = P("one_stem", 122); rect(bl, br, T - P("one_bar", 111), T); rect(br - v, br, B, T); }},
{'2', [] {
    double v = DV("2"), h = DH("2");
    pen({{P("2.l", 65) + v / 2, P("2.yu", 508), 90, v}, {P("2.x", 400), bt - h / 2, 0, h}, {P("2.r", 744) - v / 2, P("2.y", 590), 270, v}, {P("2.xm", 420), P("2.ym", 360), 180 + P("2.ang", 18), P("2.s", 108)}, {bl + v / 2, B, 270, v}},
        {Kdig("2"), Kdig("2"), arcs("arc_dspine", "2", .6, .6), arcs("arc_dspine", "2", .6, .6)});
    rect(bl + 37, P("2.br", 749), B, B + DB("2"));
}},
{'3', [] {
    double v = DV("3"), h = DH("3"), y = P("3.y", 395), xm = P("3.xm", 480, 12), hm = P("3.mid", 97);
    pen({{P("3.l", 62) + v / 2, P("3.yu", 560), 90, v}, {P("3.x", 400), bt - h / 2, 0, h}, {P("3.r", 744) - v / 2, P("3.y1", 595), 270, v}, {xm, y, 180, hm}, {P("3.b", 222), y, 180, hm}}, {Kdig("3"), Kdig("3"), arcs("arc_3")});
    pen({{P("3.b", 222), y, 0, hm}, {xm, y, 0, hm}, {br - v / 2, P("3.y2", 190), 270, v}, {P("3.x2", 400), bb + h / 2, 180, h}, {bl + v / 2, P("3.yl", 236), 90, v}}, {arcs("arc_3"), arcs("arc_3"), Kdig("3")});
}},
{'4', [] {
    double v = P("4.v", 115), x = P("4.x", 716), y = P("4.y", 187), h = DB("4"), w = P("4.w", 150), xt = P("4.xt", 540);
    rect(x - v, x, B, bt);
    rect(bl, br, y - h / 2, y + h / 2);
    double yl = y + P("4.yl", 60);
    Line a = through({bl, yl}, {xt, bt}), b{{bl + w, yl}, a.d};
    poly({{bl, y}, {bl, yl}, {xt, bt}, {x - v / 2, bt}, {x - v / 2, b.p.y + b.d.y * (x - v / 2 - b.p.x) / b.d.x}, {xat(b, y), y}});
}},
{'5', [] {
    double v = DV("5"), h = DH("5"), h1 = DB("5");
    double xt = P("5.xt", 97), w = P("5.w", 112), yb = P("5.yb", 318);
    rect(bl + 53, P("5.r", 720), T - h1, T);
    strip(P("5.xb", 78), yb, xt, T, w);
    pen({{P("5.xb", 78) + w - 1, yb + P("5.jt", 85 * heavy, 10) / 2 / std::cos(P("5.ja", 35, 8) * M_PI / 180), P("5.ja", 35, 8), P("5.jt", 85 * heavy, 10), 2}, {P("5.x", 420), P("5.yt", 518) - h / 2, 0, h}, {br - v / 2, P("5.y", 235), 270, v}, {P("5.x2", 400), bb + h / 2, 180, h}, {bl + v / 2, P("5.yl", 214), 90, v}},
        {arcs("arc_5"), Kdig("5"), Kdig("5"), Kdig("5")});
}},
{'6', [] {
    double v = DV("6"), h = DH("6"), x = P("6.x", 415);
    pen({{P("6.r", 735) - v / 2, P("6.yu", 565), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, P("6.y", 360), 270, v}, {x, bb + h / 2, 0, h}, {br - v / 2, P("6.y2", 220), 90, v}, {P("6.x3", 420), P("6.yt", 500) - h / 2, 180, h}, {bl + 84, P("6.jy", 400, 25), 180 + P("6.ja", 35, 8), P("6.jt", 85 * heavy, 10), 2}},
        {Kdig("6"), arcs("arc_6"), arcs("arc_6"), Kdig("6"), Kdig("6"), arcs("arc_5")});
}},
{'9', [] {
    double v = DV("9"), h = DH("9"), x = bl + br - P("9.x", 415), yy = bt + bb;
    pen({{bl + br - P("9.r", 735) + v / 2, yy - P("9.yu", 565), 270, v}, {x, bb + h / 2, 0, h}, {br - v / 2, yy - P("9.y", 360), 90, v}, {x, bt - h / 2, 180, h}, {bl + v / 2, yy - P("9.y2", 220), 270, v}, {bl + br - P("9.x3", 420), yy - P("9.yt", 500) + h / 2, 0, h}, {br - 86, yy - P("9.jy", 400, 25), P("6.ja", 35, 8), P("6.jt", 85 * heavy, 10), 2}},
        {Kdig("9"), arcs("arc_6"), arcs("arc_6"), Kdig("9"), Kdig("9"), arcs("arc_5")});
}},
{'7', [] {
    double w = P("7.w", 135), h = DB("7"), yr = T - P("7.cr", 60), xb = P("7.xb", 95);
    Line dr = through({xb + w, B}, {br, yr}), dl{{xb, B}, dr.d};
    poly({{xb, B}, {xb + w, B}, {br, yr}, {br, T}, {bl, T}, {bl, T - h}, {xat(dl, T - h), T - h}});
}},
{'8', [] {
    double v = DV("8"), h = DH("8"), y = P("8.y", 395), l = P("8.l", 70);
    K o = arcs("arc_8", "8"), w = arcs("arc_waist", "8", .6, .6);
    ring(l, bl + br - l, y - h / 2, bt, v, h, o, w, P("8.yu", 10, 15));
    ring(bl, br, bb, y + h / 2, v, h, w, o, P("8.yl", -10, 15));
}},
{'&', [] {
    double v = P("and_v", 112), h = P("and_h", 98), d = P("and_d", 112), l = P("&.l", 85), r = P("&.r", 560);
    double a = P("&.a", 135);
    pen({{P("&.fx", 790), B, a, d, 1}, {P("&.cx", 300), B + (P("&.fx", 790) - P("&.cx", 300)) * -std::tan(a * M_PI / 180), a, d}, {l + v / 2, P("&.y1", 610), 90, v}, {P("&.x1", 320), bt - h / 2, 0, h}, {r - v / 2, P("&.y2", 620), 270, v},
         {P("&.mx", 330), P("&.my", 430), 180 + P("&.ma", 25), P("&.mt", 100)}, {bl + v / 2, P("&.y3", 190), 270, v}, {P("&.x2", 350), OB + h / 2, 0, h}, {P("&.tr", 735) - v / 2, P("&.ty", 322), 90, v}},
        {arcs("arc_and", nullptr, .6, .6), arcs("arc_and", nullptr, .6, .6), arcs("arc_and", nullptr, .6, .6), arcs("arc_and", nullptr, .6, .6), arcs("arc_andm", nullptr, .6, .6), arcs("arc_andm", nullptr, .6, .6), arcs("arc_and", nullptr, .6, .6), arcs("arc_andt", nullptr, .6, .6)});
}},
{'.', [] { rect(bl, br, B, bt); }},
{':', [] { double h = box('.').t - box('.').b; rect(bl, br, B, B + h); rect(bl, br, X - h, X); }},
{'-', [] { rect(bl, br, bb, bt); }},
{';', [] { rect(bl, br, X - (box('.').t - box('.').b), X); comma(bl, br, box(',').t); }},
{',', [] { comma(bl, br, bt); }},
{'/', [] { double w = P("slash_w", 125); strip(bl, B, br - w, T, w); }},
{'(', [] { double v = P("par_w", 108), a = P("par_a", 62), t = P("par_t", 110); double hw = t / 2 / std::sin(a * M_PI / 180); pen({{br - hw, bt, a + 180, t, 1}, {bl + v / 2, (bt + bb) / 2, 270, v}, {br - hw, bb, 360 - a, t, 1}}, {arcs("arc_par", nullptr, .6, .6)}); }},
{')', [] { double v = P("par_w", 108), a = P("par_a", 62), t = P("par_t", 110); double hw = t / 2 / std::sin(a * M_PI / 180); pen({{bl + hw, bt, 360 - a, t, 1}, {br - v / 2, (bt + bb) / 2, 270, v}, {bl + hw, bb, 180 + a, t, 1}}, {arcs("arc_par", nullptr, .6, .6)}); }},
{'\'', [] { double b = P("quote_b", 100); poly({{(bl + br) / 2 - b / 2, bb}, {(bl + br) / 2 + b / 2, bb}, {br, bt}, {bl, bt}}); }},
{'!', [] { double b = P("ex_b", 90), t = P("ex_t", 126); rect(bl, br, B, P("ex_dot", 130)); poly({{(bl + br) / 2 - b / 2, P("ex_y", 190)}, {(bl + br) / 2 + b / 2, P("ex_y", 190)}, {(bl + br) / 2 + t / 2, bt}, {(bl + br) / 2 - t / 2, bt}}); }},
{'?', [] {
    double v = DV("?"), h = DH("?"), x = P("?.xs", 345), s = P("?.s", 113);
    pen({{bl + v / 2, P("?.yu", 486), 90, v}, {P("?.x", 400), bt - h / 2, 0, h}, {br - v / 2, P("?.y", 590), 270, v}, {P("?.xm", 480), P("?.ym", 400), 180 + P("?.ang", 25), P("?.sm", 106)}, {x, P("?.y3", 215, 10), 270, s}, {x, P("ex_y", 190), 270, s}},
        {Kdig("?"), Kdig("?"), arcs("arc_dspine", "?", .6, .6), arcs("arc_q", nullptr, .6, .6)});
    rect(P("?.dx", 370) - (box('!').r - box('!').l) / 2, P("?.dx", 370) + (box('!').r - box('!').l) / 2, B, P("ex_dot", 130));
}},
{'%', [] {
    double v = P("pc_v", 100), h = P("pc_h", 85), w = P("pc_wd", 345), t = P("pc_ht", 440), s = P("pc_s", 115);
    ring(bl, bl + w, bt - t, bt, v, h, arcs("arc_pc"), arcs("arc_pc"));
    ring(br - w, br, bb, bb + t, v, h, arcs("arc_pc"), arcs("arc_pc"));
    strip(P("pc_xb", 90), B, P("pc_xt", 750), T, s);
}},
{'+', [] { double x = (bl + br) / 2, y = P("plus_y", 288), v = P("plus_v", 97), h = P("plus_h", 94); rect(bl, br, y - h / 2, y + h / 2); rect(x - v / 2, x + v / 2, bb, bt); }},

#include "latin.inc"
#include "cyrillic.inc"
#include "symbols.inc"
};
