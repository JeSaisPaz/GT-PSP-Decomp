// Letters of the menu font built from a few shared strokes and arcs, fitted to all glyph pictures at once.
//
// Every letter is made of rectangles, straight strips and "pen" strokes: a path through nodes at the
// extremes, with a thickness at each node and one cubic per side between two nodes. Stem widths, bar
// heights and arc fullness are parameters of the whole font (glyphs.inc); least squares moves them
// against four pictures of each letter: 18 px, 18 px slanted, 12 px, 12 px slanted (ltn0, 2, 8, 10 share one
// set of outlines, ltn4, 6, 12, 14 the bold one). Units: 1/1000 em, y up, baseline 0.
//
// build: g++ -std=c++17 -O2 -march=native -ffast-math letters.cpp -o letters -lpthread
// usage: letters <pics.txt> <params.tsv> fit <iterations> [letters] | report [chars] |
//        svg <dir> | shape
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
using std::string;
using std::vector;

struct Pt { double x, y; };
static Pt operator+(Pt a, Pt b) { return {a.x + b.x, a.y + b.y}; }
static Pt operator-(Pt a, Pt b) { return {a.x - b.x, a.y - b.y}; }
static Pt operator*(Pt a, double k) { return {a.x * k, a.y * k}; }
static double cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
static double len(Pt a) { return std::hypot(a.x, a.y); }

struct Seg { bool line; Pt a, b, p; };
struct Contour { Pt s; vector<Seg> g; };
struct Glyph {
    vector<Contour> c;
    vector<double> soft;  // residuals of the form itself: curvature jumps, parameter means
};

// ---- parameters -------------------------------------------------------------------------------
struct Param { string name; double v, step, mean, sigma; };
static vector<Param> g_par;
static std::map<string, int> g_idx;
static bool g_register = true;
static thread_local int t_over = -1;
static thread_local double t_val = 0;
static thread_local vector<int>* t_used = nullptr;
static thread_local Glyph* t_g = nullptr;

// Value of a named parameter. sigma > 0 pulls it to `init` with that spread.
static double P(const string& n, double init, double sigma = 0) {
    auto it = g_idx.find(n);
    if (it == g_idx.end()) {
        if (!g_register) { fprintf(stderr, "late parameter %s\n", n.c_str()); exit(2); }
        g_idx[n] = (int)g_par.size();
        g_par.push_back({n, init, std::fabs(init) < 3 ? 0.004 : 0.4, init, sigma});
        it = g_idx.find(n);
    }
    int i = it->second;
    g_par[i].sigma = sigma, g_par[i].mean = init;
    if (t_used && std::find(t_used->begin(), t_used->end(), i) == t_used->end()) t_used->push_back(i);
    double v = i == t_over ? t_val : g_par[i].v;
    return v;
}
static void soft(double r) { if (t_g) t_g->soft.push_back(r); }

// ---- drawing ----------------------------------------------------------------------------------
static double area(const Contour& c) {
    double a = 0;
    Pt p = c.s;
    for (auto& s : c.g) {
        if (s.line) a += cross(p, s.p);
        else a += cross(p, s.a) * .6 + cross(p, s.b) * .3 + cross(p, s.p) * .1 + cross(s.a, s.b) * .3 +
                  cross(s.a, s.p) * .3 + cross(s.b, s.p) * .6;
        p = s.p;
    }
    return (a + cross(p, c.s)) / 2;
}
static Contour reversed(const Contour& c) {
    Contour r;
    vector<Pt> at{c.s};
    for (auto& s : c.g) at.push_back(s.p);
    r.s = at.back();
    for (int i = (int)c.g.size() - 1; i >= 0; --i) r.g.push_back({c.g[i].line, c.g[i].b, c.g[i].a, at[i]});
    return r;
}
static void add(Contour c) { t_g->c.push_back(area(c) < 0 ? reversed(c) : c); }
static void poly(std::initializer_list<Pt> v) {
    Contour c;
    c.s = *v.begin();
    for (auto it = v.begin() + 1; it != v.end(); ++it) c.g.push_back({true, {}, {}, *it});
    add(c);
}
static void hole(std::initializer_list<Pt> v) {
    poly(v);
    t_g->c.back() = reversed(t_g->c.back());
}
static void rect(double x0, double x1, double y0, double y1) { poly({{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}}); }
// Straight stroke with horizontal cuts: left edge from (xb, yb) to (xt, yt), horizontal width w.
static void strip(double xb, double yb, double xt, double yt, double w) {
    poly({{xb, yb}, {xb + w, yb}, {xt + w, yt}, {xt, yt}});
}
struct Line { Pt p, d; };
static Line through(Pt a, Pt b) { return {a, b - a}; }
static Pt meet(Line a, Line b) { return a.p + a.d * (cross(b.p - a.p, b.d) / cross(a.d, b.d)); }
static double xat(Line l, double y) { return l.p.x + l.d.x * (y - l.p.y) / l.d.y; }

struct N { double x, y, ang, t; double cut = 0; };  // cut 1: end cut horizontal, 2: vertical
struct K { double oh, ov, ih, iv; };                // handle lengths, outer/inner side, at horizontal/vertical tangents

static double curv0(Pt a, Pt b, Pt c) { double l = len(b - a); return l < 1e-6 ? 0 : 2. / 3 * cross(b - a, c - b) / (l * l * l); }

static void pen(const vector<N>& n, const vector<K>& ks, bool closed = false, double smooth = 1.0) {
    int cnt = (int)n.size(), segs = closed ? cnt : cnt - 1;
    Contour side[2];
    vector<Pt> d(cnt), at[2];
    for (int i = 0; i < cnt; ++i) {
        double a = n[i].ang * M_PI / 180;
        d[i] = {std::cos(a), std::sin(a)};
        Pt nn{-d[i].y, d[i].x};
        double sl = 0;
        if (n[i].cut == 1) sl = -n[i].t / 2 * d[i].x / d[i].y;
        if (n[i].cut == 2) sl = n[i].t / 2 * d[i].y / d[i].x;
        Pt c{n[i].x, n[i].y};
        at[0].push_back(c + nn * (n[i].t / 2) + d[i] * sl);
        at[1].push_back(c - nn * (n[i].t / 2) - d[i] * sl);
    }
    for (int s = 0; s < 2; ++s) {
        side[s].s = at[s][0];
        for (int i = 0; i < segs; ++i) {
            int j = (i + 1) % cnt;
            Pt a = at[s][i], b = at[s][j];
            double turn = cross(d[i], d[j]);
            if (std::fabs(turn) < 1e-3) { side[s].g.push_back({true, {}, {}, b}); continue; }
            const K& k = ks[std::min<size_t>(i, ks.size() - 1)];
            bool inner = (turn > 0) == (s == 0);
            Pt x = meet({a, d[i]}, {b, d[j]});
            bool h0 = std::fabs(d[i].x) > std::fabs(d[i].y), h1 = std::fabs(d[j].x) > std::fabs(d[j].y);
            double k0 = inner ? (h0 ? k.ih : k.iv) : (h0 ? k.oh : k.ov);
            double k1 = inner ? (h1 ? k.ih : k.iv) : (h1 ? k.oh : k.ov);
            for (double q : {k0, k1}) soft(80 * std::max(0., q - .95)), soft(80 * std::max(0., .35 - q));
            side[s].g.push_back({false, a + (x - a) * k0, b + (x - b) * k1, b});
        }
        for (int i = closed ? 0 : 1; i < segs; ++i) {
            const Seg &u = side[s].g[(i + segs - 1) % segs], &v = side[s].g[i];
            if (u.line || v.line) continue;
            double k0 = -curv0(at[s][i], u.b, u.a), k1 = curv0(at[s][i], v.a, v.b);
            soft(smooth * 2 * (k0 - k1) / (std::fabs(k0) + std::fabs(k1) + 5e-4));
        }
    }
    if (closed) {
        double a0 = area(side[0]), a1 = area(side[1]);
        Contour &o = std::fabs(a0) > std::fabs(a1) ? side[0] : side[1], &in = std::fabs(a0) > std::fabs(a1) ? side[1] : side[0];
        add(o);
        t_g->c.push_back(area(in) > 0 ? reversed(in) : in);
        return;
    }
    Contour r = side[0], back = reversed(side[1]);
    r.g.push_back({true, {}, {}, back.s});
    for (auto& g : back.g) r.g.push_back(g);
    add(r);
}

// Outline drawn by hand: straight lines and arcs given by their end directions (degrees).
struct Draw {
    Contour c;
    Pt p;
    explicit Draw(Pt s) : c{s, {}}, p(s) {}
    Draw& line(Pt q) { c.g.push_back({true, {}, {}, q}), p = q; return *this; }
    Draw& arc(double a0, Pt q, double a1, double k0, double k1) {
        Pt d0{std::cos(a0 * M_PI / 180), std::sin(a0 * M_PI / 180)}, d1{std::cos(a1 * M_PI / 180), std::sin(a1 * M_PI / 180)};
        Pt x = meet({p, d0}, {q, d1});
        for (double k : {k0, k1}) soft(80 * std::max(0., k - .95)), soft(80 * std::max(0., .35 - k));
        c.g.push_back({false, p + (x - p) * k0, q + (x - q) * k1, q}), p = q;
        return *this;
    }
    // Gentle bend off the direction d of a straight edge (bend) and back onto it (unbend).
    Draw& bend(Pt d, Pt q) {
        Pt a = p + d * (.55 * len(q - p) / len(d));
        c.g.push_back({false, a, a + (q - a) * .4, q}), p = q;
        return *this;
    }
    Draw& unbend(Pt q, Pt d) {
        Pt b = q - d * (.55 * len(q - p) / len(d));
        c.g.push_back({false, b + (p - b) * .4, b, q}), p = q;
        return *this;
    }
    void done() { add(c); }
};

// ---- pictures ---------------------------------------------------------------------------------
struct Pic { int w, h, x, y; double bb[4]; vector<int> q; };
// The four pictures: upright and slanted at 18 px, upright and slanted at 12 px.
static const double kScale[4] = {.018, .018, .012, .012}, kShear[4] = {0, .2126, 0, .2126};
static std::map<int, Pic> g_pic[4];

struct Box { double l, r, t, b; };
static Box box(int ch) {
    const double* b = g_pic[0].at(ch).bb;
    return {b[0] / 1.152, b[1] / 1.152, b[2] / 1.152, b[3] / 1.152};
}
static thread_local double bl, br, bt, bb;
static void base(int ch);  // another letter, in its own box

static void flatten(const Glyph& g, vector<vector<Pt>>& out) {
    out.clear();
    for (auto& c : g.c) {
        vector<Pt> v{c.s};
        Pt p = c.s;
        for (auto& s : c.g) {
            if (s.line) v.push_back(s.p);
            else for (int i = 1; i <= 20; ++i) {
                double t = i / 20., u = 1 - t;
                v.push_back(p * (u * u * u) + s.a * (3 * u * u * t) + s.b * (3 * u * t * t) + s.p * (t * t * t));
            }
            p = s.p;
        }
        out.push_back(v);
    }
}
// Exact-area coverage (nonzero winding) in cells of 1 px; x0 = left column, top = upper edge of row 0.
static void raster(const vector<vector<Pt>>& pl, double sc, double sh, double x0, double top, int w, int h, vector<double>& cov) {
    cov.assign(w * h, 0);
    struct E { double x0, y0, x1, y1; int d; };
    thread_local vector<E> es;
    thread_local vector<double> ys;
    es.clear(), ys.clear();
    for (auto& v : pl) for (size_t i = 0; i < v.size(); ++i) {
        Pt a = v[i], b = v[(i + 1) % v.size()];
        double ax = (a.x + sh * a.y) * sc - x0, ay = top - a.y * sc, bx = (b.x + sh * b.y) * sc - x0, by = top - b.y * sc;
        if (std::fabs(ay - by) < 1e-9) continue;
        if (ay < by) es.push_back({ax, ay, bx, by, 1}); else es.push_back({bx, by, ax, ay, -1});
        ys.push_back(ay), ys.push_back(by);
    }
    for (int i = 0; i <= h * 8; ++i) ys.push_back(i / 8.);
    std::sort(ys.begin(), ys.end());
    ys.erase(std::unique(ys.begin(), ys.end(), [](double a, double b) { return b - a < 1e-9; }), ys.end());
    thread_local vector<vector<std::pair<double, int>>> rows;
    if (rows.size() < ys.size()) rows.resize(ys.size());
    for (size_t i = 0; i < ys.size(); ++i) rows[i].clear();
    for (auto& e : es) {
        size_t i = std::lower_bound(ys.begin(), ys.end(), e.y0 - 1e-8) - ys.begin();
        double m = (e.x1 - e.x0) / (e.y1 - e.y0);
        for (; i + 1 < ys.size() && (ys[i] + ys[i + 1]) / 2 < e.y1; ++i)
            rows[i].push_back({e.x0 + m * ((ys[i] + ys[i + 1]) / 2 - e.y0), e.d});
    }
    for (size_t i = 0; i + 1 < ys.size(); ++i) {
        double ym = (ys[i] + ys[i + 1]) / 2, dy = ys[i + 1] - ys[i];
        if (ym < 0 || ym >= h || rows[i].empty()) continue;
        auto& r = rows[i];
        std::sort(r.begin(), r.end());
        double* line = &cov[(int)ym * w];
        int wind = 0;
        for (size_t k = 0; k + 1 < r.size(); ++k) {
            wind += r[k].second;
            if (!wind) continue;
            double a = std::max(0., r[k].first), b = std::min((double)w, r[k + 1].first);
            for (int x = (int)a; x < w && x < b; ++x) line[x] += dy * (std::min(b, x + 1.) - std::max(a, (double)x));
        }
    }
}

#include "glyphs.inc"

// How much a picture counts: the upright 18 px one is the one to match. The slanted fonts redraw these, or
// leave them upright, and touch up a few curves elsewhere.
static double trust(int f, int ch) {
    static const std::set<int> own{'+', '/', '<', '=', '>', '@', '\\', '_', '|', 0xA1, 0xA4, 0xA6, 0xA9, 0xAC, 0xAE, 0xB1, 0xB3, 0xB8, 0xD7, 0xF7, 0x192, 0x338, 0x2039, 0x203A, 0x2122, 0x2206, 0x221A, 0x221E, 0x2248, 0x2260, 0x2264, 0x2265};
    return f == 1 || f == 3 ? (own.count(ch) ? 0 : .4) : 1;
}
static const Pic& pic(int f, int ch) { return g_pic[f].at(ch); }
static void base(int ch) {
    double keep[4] = {bl, br, bt, bb};
    Box b = box(ch);
    bl = b.l, br = b.r, bt = b.t, bb = b.b;
    kGlyphs.at(ch)();
    bl = keep[0], br = keep[1], bt = keep[2], bb = keep[3];
}
static void draw(int ch, Glyph& g) { t_g = &g; g.c.clear(), g.soft.clear(); base(ch); t_g = nullptr; }

static string utf8(int c) {
    string s;
    if (c < 0x80) return string(1, (char)c);
    if (c < 0x800) s += (char)(0xc0 | c >> 6);
    else s += (char)(0xe0 | c >> 12), s += (char)(0x80 | (c >> 6 & 63));
    return s + (char)(0x80 | (c & 63));
}
static vector<int> codes(const string& s) {
    vector<int> r;
    for (size_t i = 0; i < s.size();) {
        unsigned char c = s[i];
        int n = c < 0x80 ? 1 : c < 0xe0 ? 2 : 3, v = n == 1 ? c : n == 2 ? c & 31 : c & 15;
        for (int k = 1; k < n; ++k) v = v << 6 | (s[i + k] & 63);
        r.push_back(v), i += n;
    }
    return r;
}

// The font files' own grid: points on 1/64 px of the 18 px size.
static const double kGrid = 1.152;
static void snap(Glyph& g) {
    auto f = [](Pt& p) { p.x = std::round(p.x * kGrid) / kGrid, p.y = std::round(p.y * kGrid) / kGrid; };
    for (auto& c : g.c) { f(c.s); for (auto& s : c.g) f(s.a), f(s.b), f(s.p); }
}

static int level(double c) { return std::min(15, (int)std::floor(16 * c + .5)); }
static void residuals(int ch, vector<double>& r) {
    Glyph g;
    draw(ch, g);
    r.clear();
    vector<vector<Pt>> pl;
    flatten(g, pl);
    vector<double> cov;
    for (int f = 0; f < 4; ++f) {
        if (!g_pic[f].count(ch)) continue;
        const Pic& p = pic(f, ch);
        raster(pl, kScale[f], kShear[f], p.x, p.y, p.w, p.h, cov);
        for (int i = 0; i < p.w * p.h; ++i) {
            double c = 16 * cov[i], e = c - p.q[i];
            if (p.q[i] == 0) e = std::max(0., c - .25);
            if (p.q[i] == 15) e = std::min(0., c - 15.1);
            r.push_back(e / .3 * trust(f, ch));
        }
        double b[4] = {1e9, -1e9, -1e9, 1e9};
        for (auto& v : pl) for (auto& q : v) {
            double x = (q.x + kShear[f] * q.y) * kScale[f] * 64, y = q.y * kScale[f] * 64;
            b[0] = std::min(b[0], x), b[1] = std::max(b[1], x), b[2] = std::max(b[2], y), b[3] = std::min(b[3], y);
        }
        for (int i = 0; i < 4; ++i) r.push_back((b[i] - p.bb[i]) / .6 * trust(f, ch));
    }
    r.insert(r.end(), g.soft.begin(), g.soft.end());
}

static void parallel(int n, const std::function<void(int)>& fn) {
    std::atomic<int> next{0};
    vector<std::thread> t;
    for (int i = 0; i < 4; ++i) t.emplace_back([&] { for (int k; (k = next++) < n;) fn(k); });
    for (auto& x : t) x.join();
}

static vector<int> g_chars;
static double cost() {
    vector<double> c(g_chars.size());
    parallel((int)g_chars.size(), [&](int i) { vector<double> r; residuals(g_chars[i], r); for (double v : r) c[i] += v * v; });
    double s = 0;
    for (double v : c) s += v;
    for (auto& p : g_par) if (p.sigma > 0) s += std::pow((p.v - p.mean) / p.sigma, 2);
    return s;
}
// Letters in `only` (all when empty) with the parameters no other letter uses; the rest stay as they are.
static void fit(int iters, const vector<int>& only) {
    vector<int> all = g_chars, slot(g_par.size(), 0);
    if (!only.empty()) {
        g_chars = only;
        for (int ch : all) {
            if (std::find(only.begin(), only.end(), ch) != only.end()) continue;
            vector<int> used;
            Glyph g;
            t_used = &used;
            draw(ch, g);
            t_used = nullptr;
            for (int k : used) slot[k] = -1;
        }
    }
    vector<int> par;
    for (size_t i = 0; i < slot.size(); ++i) if (slot[i] == 0) slot[i] = (int)par.size(), par.push_back((int)i);
    int n = (int)par.size();
    double lam = 1e-3, cur = cost();
    printf("%d parameters, start %.0f\n", n, cur);
    for (int it = 0; it < iters; ++it) {
        vector<double> A(n * n), b(n);
        std::mutex mu;
        parallel((int)g_chars.size(), [&](int gi) {
            int ch = g_chars[gi];
            vector<int> used;
            vector<double> r, r1, r2;
            t_used = &used;
            residuals(ch, r);
            t_used = nullptr;
            used.erase(std::remove_if(used.begin(), used.end(), [&](int k) { return slot[k] < 0; }), used.end());
            vector<vector<double>> J;
            for (int k : used) {
                double h = g_par[k].step;
                t_over = k, t_val = g_par[k].v + h;
                residuals(ch, r1);
                t_val = g_par[k].v - h;
                residuals(ch, r2);
                t_over = -1;
                for (size_t i = 0; i < r1.size(); ++i) r1[i] = (r1[i] - r2[i]) / (2 * h);
                J.push_back(r1);
            }
            std::lock_guard<std::mutex> l(mu);
            for (size_t i = 0; i < used.size(); ++i) {
                double s = 0;
                for (size_t m = 0; m < r.size(); ++m) s += J[i][m] * r[m];
                b[slot[used[i]]] -= s;
                for (size_t j = 0; j <= i; ++j) {
                    s = 0;
                    for (size_t m = 0; m < r.size(); ++m) s += J[i][m] * J[j][m];
                    A[slot[used[i]] * n + slot[used[j]]] += s;
                    if (i != j) A[slot[used[j]] * n + slot[used[i]]] += s;
                }
            }
        });
        for (int i = 0; i < n; ++i) if (const Param& p = g_par[par[i]]; p.sigma > 0) {
            double w = 1 / (p.sigma * p.sigma);
            A[i * n + i] += w, b[i] -= w * (p.v - p.mean);
        }
        bool ok = false;
        double was = cur;
        for (int tr = 0; tr < 8 && !ok; ++tr) {
            vector<double> L = A, x = b;
            for (int i = 0; i < n; ++i) L[i * n + i] += lam * A[i * n + i] + 1e-9;
            for (int i = 0; i < n; ++i) for (int j = 0; j <= i; ++j) {
                double s = L[i * n + j];
                for (int k = 0; k < j; ++k) s -= L[i * n + k] * L[j * n + k];
                L[i * n + j] = i == j ? std::sqrt(std::max(s, 1e-12)) : s / L[j * n + j];
            }
            for (int i = 0; i < n; ++i) { for (int k = 0; k < i; ++k) x[i] -= L[i * n + k] * x[k]; x[i] /= L[i * n + i]; }
            for (int i = n - 1; i >= 0; --i) { for (int k = i + 1; k < n; ++k) x[i] -= L[k * n + i] * x[k]; x[i] /= L[i * n + i]; }
            vector<Param> keep = g_par;
            for (int i = 0; i < n; ++i) {
                double lim = g_par[par[i]].step * 40;
                g_par[par[i]].v += std::max(-lim, std::min(lim, x[i]));
            }
            double c = cost();
            if (c < cur) cur = c, lam = std::max(lam / 5, 1e-7), ok = true;
            else g_par = keep, lam *= 6;
        }
        if (it % 5 == 0 || !ok) printf("  %3d  %.1f  lambda %.1e\n", it, cur, lam);
        if (!ok || was - cur < 1e-5 * cur) break;
    }
    printf("end %.1f\n", cur);
    g_chars = all;
}

// Levels of our letter against the picture's levels, after the same 16-level rounding.
static void report(const string& list) {
    vector<int> show = codes(list);
    auto shown = [&](int ch) { return std::find(show.begin(), show.end(), ch) != show.end(); };
    printf("char\tpixels\tsame\toff1\toff2\toff3+\tmax\trms\tbox64\n");
    int tot[5] = {};
    for (int ch : g_chars) {
        Glyph g;
        draw(ch, g);
        snap(g);
        vector<vector<Pt>> pl;
        flatten(g, pl);
        for (int f = 0; f < 4; ++f) {
            if (!g_pic[f].count(ch)) continue;
            const Pic& p = pic(f, ch);
            vector<double> cov;
            raster(pl, kScale[f], kShear[f], p.x, p.y, p.w, p.h, cov);
            int c[4] = {}, mx = 0;
            double ss = 0, bad = 0;
            for (int i = 0; i < p.w * p.h; ++i) {
                int d = std::abs(level(cov[i]) - p.q[i]);
                c[std::min(d, 3)]++, mx = std::max(mx, d), ss += d * d;
            }
            double b[4] = {1e9, -1e9, -1e9, 1e9};
            for (auto& v : pl) for (auto& q : v) {
                double x = (q.x + kShear[f] * q.y) * kScale[f] * 64, y = q.y * kScale[f] * 64;
                b[0] = std::min(b[0], x), b[1] = std::max(b[1], x), b[2] = std::max(b[2], y), b[3] = std::min(b[3], y);
            }
            for (int i = 0; i < 4; ++i) bad = std::max(bad, std::fabs(b[i] - p.bb[i]));
            if (f == 0) { tot[0] += p.w * p.h; for (int i = 0; i < 4; ++i) tot[i + 1] += c[i]; }
            if (f == 0 || shown(ch)) printf("%s %d\t%d\t%d\t%d\t%d\t%d\t%d\t%.2f\t%.1f\n", utf8(ch).c_str(), f, p.w * p.h, c[0], c[1], c[2], c[3], mx, std::sqrt(ss / (p.w * p.h)), bad);
            if (shown(ch)) for (int y = 0; y < p.h; ++y) {
                printf("%4d  ", p.y - y);
                for (int x = 0; x < p.w; ++x) printf("%c", p.q[y * p.w + x] ? "0123456789abcdef"[p.q[y * p.w + x]] : '.');
                printf("   ");
                for (int x = 0; x < p.w; ++x) { int v = level(cov[y * p.w + x]); printf("%c", v ? "0123456789abcdef"[v] : '.'); }
                printf("   ");
                for (int x = 0; x < p.w; ++x) { int v = level(cov[y * p.w + x]) - p.q[y * p.w + x]; if (v) printf("%+3d", v); else printf("  ."); }
                printf("\n");
            }
        }
    }
    printf("all\t%d\t%d\t%d\t%d\t%d\n", tot[0], tot[1], tot[2], tot[3], tot[4]);
}

// Form check on the drawn outlines: corners (over 8 degrees), kinks (a smooth joint off by 1 to 8 degrees:
// must be 0), changes of bending direction inside smooth runs, and control points outside the letter's box.
static int shape() {
    printf("char\tstrokes\tpoints\tcorners\tkinks\tbends\toutside\n");
    int kinks = 0, outside = 0;
    for (int ch : g_chars) {
        Glyph g;
        draw(ch, g);
        snap(g);
        int pts = 0, cor = 0, kin = 0, bend = 0, out = 0;
        double x0 = 1e9, x1 = -1e9, y0 = 1e9, y1 = -1e9;
        vector<vector<Pt>> pl;
        flatten(g, pl);
        for (auto& v : pl) for (Pt q : v) x0 = std::min(x0, q.x), x1 = std::max(x1, q.x), y0 = std::min(y0, q.y), y1 = std::max(y1, q.y);
        for (auto& c : g.c) {
            vector<Seg> s;
            vector<Pt> from;
            Pt p = c.s;
            auto put = [&](const Seg& q) { if (len(q.p - p) > .5) s.push_back(q), from.push_back(p); p = q.p; };
            for (auto& q : c.g) put(q);
            put({true, {}, {}, c.s});
            int n = (int)s.size(), last = 0;
            pts += n;
            auto head = [&](int i) { return s[i].line ? s[i].p - from[i] : s[i].a - from[i]; };
            auto tail = [&](int i) { return s[i].line ? s[i].p - from[i] : s[i].p - s[i].b; };
            int start = 0;
            for (int i = 0; i < n; ++i) {
                Pt a = tail((i + n - 1) % n), b = head(i);
                double t = std::fabs(std::atan2(cross(a, b), a.x * b.x + a.y * b.y)) * 180 / M_PI;
                if (t > 8) ++cor, start = i;
                // a handle of l units on the 1/64 px grid cannot point more exactly than half a grid step
                else if (t > 1 + 90 / M_PI / kGrid * (1 / len(a) + 1 / len(b))) ++kin, printf("  kink %s at %.0f,%.0f: %.1f degrees\n", utf8(ch).c_str(), from[i].x, from[i].y, t);
            }
            for (int k = 0; k < n; ++k) {
                int i = (start + k) % n;
                Pt a = tail((i + n - 1) % n), b = head(i);
                if (std::fabs(std::atan2(cross(a, b), a.x * b.x + a.y * b.y)) > 8 * M_PI / 180) last = 0;
                if (s[i].line) continue;
                for (Pt q : {s[i].a, s[i].b}) out += q.x < x0 - .5 || q.x > x1 + .5 || q.y < y0 - .5 || q.y > y1 + .5;
                for (int j = 1; j < 20; ++j) {
                    double t = j / 20., u = 1 - t;
                    Pt d1 = (s[i].a - from[i]) * (u * u) + (s[i].b - s[i].a) * (2 * u * t) + (s[i].p - s[i].b) * (t * t);
                    Pt d2 = (s[i].b - s[i].a * 2 + from[i]) * u + (s[i].p - s[i].b * 2 + s[i].a) * t;
                    double k2 = 2 * cross(d1, d2) / std::pow(len(d1), 3);
                    int sg = k2 > 2e-4 ? 1 : k2 < -2e-4 ? -1 : 0;
                    if (sg && last && sg != last) ++bend, printf("  bend %s at %.0f,%.0f\n", utf8(ch).c_str(), from[i].x * u + s[i].p.x * t, from[i].y * u + s[i].p.y * t);
                    if (sg) last = sg;
                }
            }
        }
        printf("%s\t%d\t%d\t%d\t%d\t%d\t%d\n", utf8(ch).c_str(), (int)g.c.size(), pts, cor, kin, bend, out);
        kinks += kin, outside += out;
    }
    printf("kinks %d, points outside %d\n", kinks, outside);
    return kinks + outside > 0;
}

static string path(const Glyph& g, const std::function<Pt(Pt)>& f) {
    string s;
    char b[160];
    for (auto& c : g.c) {
        Pt p = f(c.s);
        snprintf(b, sizeof b, "M%.0f %.0f", p.x, p.y), s += b;
        for (auto& q : c.g) {
            Pt e = f(q.p), a = f(q.a), d = f(q.b);
            if (q.line) snprintf(b, sizeof b, "L%.0f %.0f", e.x, e.y);
            else snprintf(b, sizeof b, "C%.0f %.0f %.0f %.0f %.0f %.0f", a.x, a.y, d.x, d.y, e.x, e.y);
            s += b;
        }
        s += "Z";
    }
    return s;
}

int main(int argc, char** argv) {
    if (argc < 4) return 2;
    std::ifstream in(argv[1]);
    for (string l; std::getline(in, l);) {
        std::istringstream s(l);
        int f, ch, adv;
        Pic p;
        s >> f >> ch >> p.w >> p.h >> p.x >> p.y >> p.bb[0] >> p.bb[1] >> p.bb[2] >> p.bb[3] >> adv;
        p.q.resize(p.w * p.h);
        for (int& v : p.q) s >> v;
        g_pic[f][ch] = p;
    }
    // Columns are counted from floor(left bearing), rows down from the picture's top.
    if (g_pic[0].count('H')) heights();
    for (auto& g : kGlyphs) if (g_pic[0].count(g.first)) g_chars.push_back(g.first);
    for (int ch : g_chars) { Glyph g; draw(ch, g); }
    g_register = false;
    {
        std::ifstream pf(argv[2]);
        string n;
        double v;
        while (pf >> n >> v) if (g_idx.count(n)) g_par[g_idx[n]].v = v;
    }
    string cmd = argv[3], arg = argc > 4 ? argv[4] : "";
    if (cmd == "fit") {
        fit(atoi(arg.c_str()), codes(argc > 5 ? argv[5] : ""));
        FILE* o = fopen(argv[2], "w");
        for (auto& p : g_par) fprintf(o, "%s\t%.5g\n", p.name.c_str(), p.v);
        fclose(o);
    } else if (cmd == "report") report(arg);
    else if (cmd == "shape") return shape();
    else if (cmd == "svg") {
        for (int ch : g_chars) {
            Glyph g;
            draw(ch, g);
            const Pic& p = pic(0, ch);
            char n[600];
            snprintf(n, sizeof n, "%s/U+%04X.svg", arg.c_str(), ch);
            FILE* o = fopen(n, "w");
            // Integer 1/64 px inside; the view box is the picture's cell of the 18 px glyph.
            string d = path(g, [](Pt q) { return Pt{std::round(q.x * kGrid), -std::round(q.y * kGrid)}; });
            fprintf(o, "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"%d\" height=\"%d\" viewBox=\"%d %d %d %d\"><path d=\"%s\" fill=\"#000\"/></svg>\n",
                    p.w, p.h, p.x * 64, -p.y * 64, p.w * 64, p.h * 64, d.c_str());
            fclose(o);
        }
    }
}
