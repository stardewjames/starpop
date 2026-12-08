// STARPOP PANIC! — core: math, palette, pixel canvas, sprites, font, view and input.
#pragma once
#include <SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <set>
#include <string>
#include <vector>

using std::make_shared;
using std::shared_ptr;
using std::string;
using std::vector;

// World: lateral x in [0,W], forward y in [0,H]; the player lives near y=H.
// Portrait shows it as-is; landscape rotates it 90deg clockwise (forward = right).
constexpr int W = 180, H = 320;
constexpr double PI = 3.14159265358979323846, TAU = PI * 2;

// ---------- Math ----------
inline std::mt19937 &rngEngine() { static std::mt19937 e(std::random_device{}()); return e; }
inline double rnd(double a = 1) { return std::uniform_real_distribution<double>(0, 1)(rngEngine()) * a; }
inline double rnd(double a, double b) { return a + rnd() * (b - a); }
inline int rndi(int a, int b) { return a + (int)std::floor(rnd() * (b - a + 1)); }
template <class T> T pick(std::initializer_list<T> l) { return *(l.begin() + (size_t)(rnd() * l.size())); }
inline double clampd(double v, double a, double b) { return v < a ? a : v > b ? b : v; }
inline double lerp(double a, double b, double t) { return a + (b - a) * t; }
inline double d2(double ax, double ay, double bx, double by) { double dx = ax - bx, dy = ay - by; return dx * dx + dy * dy; }
inline double angTo(double ax, double ay, double bx, double by) { return std::atan2(by - ay, bx - ax); }
inline double angDiff(double a, double b) {
  double d = std::fmod(a - b, TAU);
  if (d > PI) d -= TAU;
  if (d < -PI) d += TAU;
  return d;
}
inline int jr(double v) { return (int)std::floor(v + 0.5); }  // JS Math.round
inline double segD2(double px, double py, double ax, double ay, double bx, double by) {
  double dx = bx - ax, dy = by - ay, l = dx * dx + dy * dy;
  double t = l > 0 ? clampd(((px - ax) * dx + (py - ay) * dy) / l, 0, 1) : 0;
  return d2(px, py, ax + dx * t, ay + dy * t);
}
template <class T> void compact(vector<T> &v) {
  v.erase(std::remove_if(v.begin(), v.end(), [](const T &o) { return o.dead; }), v.end());
}
template <class T> void compactP(vector<shared_ptr<T>> &v) {
  v.erase(std::remove_if(v.begin(), v.end(), [](const shared_ptr<T> &o) { return o->dead; }), v.end());
}
struct Mulberry {
  uint32_t a;
  explicit Mulberry(uint32_t s) : a(s) {}
  double operator()() {
    a += 0x6D2B79F5u;
    uint32_t t = (a ^ (a >> 15)) * (1u | a);
    t = (t + ((t ^ (t >> 7)) * (61u | t))) ^ t;
    return (double)(t ^ (t >> 14)) / 4294967296.0;
  }
};

// ---------- Palette (PICO-8) ----------
struct Col { uint8_t r, g, b, a; };
inline Col hexc(uint32_t rgb, uint8_t a = 255) { return {uint8_t(rgb >> 16), uint8_t(rgb >> 8), uint8_t(rgb), a}; }
inline Col rgba(int r, int g, int b, double a) { return {uint8_t(r), uint8_t(g), uint8_t(b), uint8_t(clampd(a, 0, 1) * 255)}; }
inline Col PAL(char c) {
  static const uint32_t t[16] = {0x000000, 0x1d2b53, 0x7e2553, 0x008751, 0xab5236, 0x5f574f, 0xc2c3c7, 0xfff1e8,
                                 0xff004d, 0xffa300, 0xffec27, 0x00e436, 0x29adff, 0x83769c, 0xff77a8, 0xffccaa};
  int i = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
  return i < 0 ? Col{0, 0, 0, 0} : hexc(t[i]);
}
inline Col withA(Col c, double a) { c.a = uint8_t(clampd(a, 0, 1) * 255); return c; }

// ---------- Software canvas (sprite/background baking) ----------
struct Canvas {
  int w = 0, h = 0;
  vector<Col> px;
  Canvas() = default;
  Canvas(int w_, int h_) : w(w_), h(h_), px(size_t(w_ * h_), Col{0, 0, 0, 0}) {}
  void put(int x, int y, Col c) {
    if (x < 0 || y < 0 || x >= w || y >= h || c.a == 0) return;
    Col &d = px[size_t(y * w + x)];
    if (c.a == 255 || d.a == 0) { d = c; return; }
    double a = c.a / 255.0, da = d.a / 255.0, oa = a + da * (1 - a);
    d.r = uint8_t((c.r * a + d.r * da * (1 - a)) / oa);
    d.g = uint8_t((c.g * a + d.g * da * (1 - a)) / oa);
    d.b = uint8_t((c.b * a + d.b * da * (1 - a)) / oa);
    d.a = uint8_t(oa * 255);
  }
  void fill(int x, int y, int ww, int hh, Col c) {
    for (int j = y; j < y + hh; j++)
      for (int i = x; i < x + ww; i++) put(i, j, c);
  }
};
template <class F> void circleRows(double cx, double cy, double r, F f) {
  int icx = jr(cx), icy = jr(cy), ir = jr(r);
  for (int dy = -ir; dy <= ir; dy++) {
    int w = jr(std::sqrt(double(ir * ir - dy * dy)));
    f(icx - w, icy + dy, w * 2 + 1);
  }
}
inline void cvCircle(Canvas &c, double cx, double cy, double r, Col col) {
  circleRows(cx, cy, r, [&](int x, int y, int w) { c.fill(x, y, w, 1, col); });
}

// ---------- GPU sprites ----------
SDL_Renderer *R = nullptr;
struct Spr {
  SDL_Texture *img = nullptr, *flash = nullptr;
  int w = 0, h = 0;
  Canvas cpu;
};
SDL_Texture *texFrom(const Canvas &c) {
  SDL_Texture *t = SDL_CreateTexture(R, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STATIC, c.w, c.h);
  SDL_UpdateTexture(t, nullptr, c.px.data(), c.w * 4);
  SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
  return t;
}
Spr makeSpr(const Canvas &c) {
  Spr s;
  s.w = c.w; s.h = c.h; s.cpu = c;
  s.img = texFrom(c);
  Canvas f = c;
  for (auto &p : f.px) if (p.a) p = Col{255, 241, 232, p.a};
  s.flash = texFrom(f);
  return s;
}
// rows of palette chars ('.' = transparent); remap recolors chars.
Spr makeSprite(const vector<string> &rows, const std::map<char, char> &remap = {}) {
  int h = (int)rows.size(), w = 0;
  for (auto &r : rows) w = std::max(w, (int)r.size());
  Canvas c(w, h);
  for (int j = 0; j < h; j++) {
    if ((int)rows[size_t(j)].size() != w) SDL_Log("sprite row width mismatch: %s row %d", rows[0].c_str(), j);
    for (int i = 0; i < (int)rows[size_t(j)].size(); i++) {
      char ch = rows[size_t(j)][size_t(i)];
      auto it = remap.find(ch);
      if (it != remap.end()) ch = it->second;
      c.put(i, j, PAL(ch));
    }
  }
  return makeSpr(c);
}
// Mirror a left half (center column included) into a full symmetric sprite.
vector<string> sym(const vector<string> &rows) {
  vector<string> out;
  for (auto &r : rows) {
    string m = r.substr(0, r.size() - 1);
    std::reverse(m.begin(), m.end());
    out.push_back(r + m);
  }
  return out;
}
template <class F> Spr bake(int w, int h, F fn) { Canvas c(w, h); fn(c); return makeSpr(c); }

// ---------- Immediate pixel drawing on the current render target ----------
inline void setCol(Col c) { SDL_SetRenderDrawColor(R, c.r, c.g, c.b, c.a); }
inline void fillRect(int x, int y, int w, int h, Col c) { setCol(c); SDL_Rect q{x, y, w, h}; SDL_RenderFillRect(R, &q); }
inline void pxCircle(double cx, double cy, double r, Col c) {
  setCol(c);
  circleRows(cx, cy, r, [](int x, int y, int w) { SDL_Rect q{x, y, w, 1}; SDL_RenderFillRect(R, &q); });
}
inline void pxRing(double cx, double cy, double r, Col c, double gap = 1.6) {
  setCol(c);
  int n = std::max(8, jr(TAU * r / gap));
  for (int i = 0; i < n; i++) {
    double a = double(i) / n * TAU;
    SDL_Rect q{jr(cx + std::cos(a) * r), jr(cy + std::sin(a) * r), 1, 1};
    SDL_RenderFillRect(R, &q);
  }
}
inline void drawSpr(const Spr &s, double x, double y, bool flash = false, double alpha = 1) {
  SDL_Texture *t = flash ? s.flash : s.img;
  SDL_Rect d{jr(x - s.w / 2.0), jr(y - s.h / 2.0), s.w, s.h};
  if (alpha < 1) SDL_SetTextureAlphaMod(t, uint8_t(clampd(alpha, 0, 1) * 255));
  SDL_RenderCopy(R, t, nullptr, &d);
  if (alpha < 1) SDL_SetTextureAlphaMod(t, 255);
}

// ---------- 3x5 pixel font ----------
static const char *fontBits(char ch) {
  switch (ch) {
    case '0': return "111101101101111"; case '1': return "010110010010111"; case '2': return "111001111100111";
    case '3': return "111001011001111"; case '4': return "101101111001001"; case '5': return "111100111001111";
    case '6': return "111100111101111"; case '7': return "111001010010010"; case '8': return "111101111101111";
    case '9': return "111101111001111";
    case 'A': return "010101111101101"; case 'B': return "110101110101110"; case 'C': return "011100100100011";
    case 'D': return "110101101101110"; case 'E': return "111100110100111"; case 'F': return "111100110100100";
    case 'G': return "011100101101011"; case 'H': return "101101111101101"; case 'I': return "111010010010111";
    case 'J': return "001001001101010"; case 'K': return "101101110101101"; case 'L': return "100100100100111";
    case 'M': return "101111111101101"; case 'N': return "110101101101101"; case 'O': return "010101101101010";
    case 'P': return "110101110100100"; case 'Q': return "010101101110011"; case 'R': return "110101110101101";
    case 'S': return "011100010001110"; case 'T': return "111010010010010"; case 'U': return "101101101101111";
    case 'V': return "101101101101010"; case 'W': return "101101111111101"; case 'X': return "101101010101101";
    case 'Y': return "101101010010010"; case 'Z': return "111001010100111";
    case ' ': return "000000000000000"; case '.': return "000000000000010"; case ',': return "000000000010100";
    case '!': return "010010010000010"; case '?': return "111001010000010"; case ':': return "000010000010000";
    case '-': return "000000111000000"; case '+': return "000010111010000"; case '/': return "001001010100100";
    case '\'': return "010010000000000"; case '(': return "010100100100010"; case ')': return "010001001001010";
    case '%': return "101001010100101"; case '>': return "100010001010100"; case '<': return "001010100010001";
    case '=': return "000111000111000"; case '*': return "000101010101000"; case '#': return "101111101111101";
    case '@': return "101111111010000"; case '"': return "101101000000000"; case '_': return "000000000000111";
    case '~': return "000000011110000";
    default: return "111001010000010";
  }
}
SDL_Texture *fontTex = nullptr;  // 96 white glyphs (ASCII 32..127), 4px cells
void buildFont() {
  Canvas c(96 * 4, 5);
  for (int k = 0; k < 96; k++) {
    const char *b = fontBits(char(32 + k));
    for (int i = 0; i < 15; i++) if (b[i] == '1') c.put(k * 4 + i % 3, i / 3, Col{255, 255, 255, 255});
  }
  fontTex = texFrom(c);
}
inline int textW(const string &s, int sc = 1) { return (int(s.size()) * 4 - 1) * sc; }
struct TO { int align = 0; int scale = 1; bool shadow = true; };  // align: 0 left, 1 center, 2 right
enum { LEFT = 0, CENTER = 1, RIGHT = 2 };
void drawText(string s, double fx, double fy, Col col, TO o = {}) {
  for (auto &ch : s) ch = (char)std::toupper((unsigned char)ch);
  int sc = o.scale, w = textW(s, sc);
  if (o.align == CENTER) fx -= std::floor(w / 2.0);
  else if (o.align == RIGHT) fx -= w;
  int x = jr(fx), y = jr(fy);
  for (int pass = o.shadow ? 0 : 1; pass < 2; pass++) {
    Col c = pass ? col : Col{0, 0, 0, col.a};
    SDL_SetTextureColorMod(fontTex, c.r, c.g, c.b);
    SDL_SetTextureAlphaMod(fontTex, c.a);
    int off = pass ? 0 : sc;
    for (size_t i = 0; i < s.size(); i++) {
      int k = (unsigned char)s[i] - 32;
      if (k <= 0 || k >= 96) continue;
      SDL_Rect src{k * 4, 0, 3, 5}, dst{x + int(i) * 4 * sc + off, y + off, 3 * sc, 5 * sc};
      SDL_RenderCopy(R, fontTex, &src, &dst);
    }
  }
}

// ---------- View: picks orientation, letterboxes, maps coordinates ----------
enum OrientMode { ORIENT_AUTO = 0, ORIENT_VERTICAL = 1, ORIENT_HORIZONTAL = 2 };
struct ViewT {
  static constexpr int topRail = 24, bottomRail = 16, railHeight = topRail + bottomRail;
  static constexpr int screenHeight(bool landscape) { return (landscape ? W : H) + railHeight; }
  bool land = true;
  int SW = H, SH = screenHeight(true), mode = ORIENT_AUTO;
  SDL_Rect dst{0, 0, 0, 0};
  int winW = 1, winH = 1, outW = 1, outH = 1;
  SDL_Texture *worldTex = nullptr, *screenTex = nullptr;
  void layout(SDL_Window *win) {
    SDL_GetWindowSize(win, &winW, &winH);
    SDL_GetRendererOutputSize(R, &outW, &outH);
    bool l = mode == ORIENT_AUTO ? outW > outH : mode == ORIENT_HORIZONTAL;
    if (l != land || !screenTex) {
      land = l;
      SW = l ? H : W; SH = screenHeight(l);
      if (screenTex) SDL_DestroyTexture(screenTex);
      screenTex = SDL_CreateTexture(R, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, SW, SH);
    }
    if (!worldTex) worldTex = SDL_CreateTexture(R, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, W, H);
    double s = std::min(outW / double(SW), outH / double(SH));
    if (s >= 3) s = std::floor(s);  // crisp integer scaling when there is room
    int dw = int(SW * s), dh = int(SH * s);
    dst = {(outW - dw) / 2, (outH - dh) / 2, dw, dh};
  }
  // window (event) coordinates -> logical screen pixels
  void toLogical(double wx, double wy, double &x, double &y) const {
    double px = wx * outW / double(winW), py = wy * outH / double(winH);
    x = (px - dst.x) * SW / double(dst.w);
    y = (py - dst.y) * SH / double(dst.h);
  }
  void w2s(double x, double y, double &sx, double &sy) const {
    if (land) { sx = H - y; sy = x; } else { sx = x; sy = y; }
    sy += topRail;
  }
  void s2wVec(double dx, double dy, double &wx, double &wy) const {
    if (land) { wx = dy; wy = -dx; } else { wx = dx; wy = dy; }
  }
} View;

// ---------- Input: keyboard, gamepad, mouse, touch ----------
enum Act { A_LEFT, A_RIGHT, A_UP, A_DOWN, A_FOCUS, A_SPECIAL, A_CONFIRM, A_BACK, A_PAUSE, A_QUIT, A_MUTE, A_REPEAT, A_COUNT };
struct PtrEvent { int type; int64_t id; double x, y; int count; };  // type 0=down 1=tap
struct PtrState { double x, y, sx, sy, moved; uint32_t t; bool btn; };
struct InputT {
  bool edge[A_COUNT] = {};
  bool padHeld[A_COUNT] = {};
  double stickX = 0, stickY = 0;
  vector<PtrEvent> events;
  std::map<int64_t, PtrState> ptrs;
  double dragX = 0, dragY = 0;
  bool usingTouch = false;
  bool keyDown[SDL_NUM_SCANCODES] = {};
  SDL_GameController *pad = nullptr;

  static void keyActs(SDL_Scancode k, vector<Act> &out) {
    switch (k) {
      case SDL_SCANCODE_LEFT: case SDL_SCANCODE_A: out.push_back(A_LEFT); break;
      case SDL_SCANCODE_RIGHT: case SDL_SCANCODE_D: out.push_back(A_RIGHT); break;
      case SDL_SCANCODE_UP: case SDL_SCANCODE_W: out.push_back(A_UP); break;
      case SDL_SCANCODE_DOWN: case SDL_SCANCODE_S: out.push_back(A_DOWN); break;
      case SDL_SCANCODE_LSHIFT: case SDL_SCANCODE_RSHIFT: out.push_back(A_FOCUS); break;
      case SDL_SCANCODE_X: case SDL_SCANCODE_SPACE: case SDL_SCANCODE_K: case SDL_SCANCODE_C:
        out.push_back(A_SPECIAL); out.push_back(A_CONFIRM); break;
      case SDL_SCANCODE_RETURN: case SDL_SCANCODE_KP_ENTER: case SDL_SCANCODE_Z: case SDL_SCANCODE_J:
        out.push_back(A_CONFIRM); break;
      case SDL_SCANCODE_ESCAPE: out.push_back(A_BACK); out.push_back(A_PAUSE); break;
      case SDL_SCANCODE_BACKSPACE: out.push_back(A_BACK); break;
      case SDL_SCANCODE_P: out.push_back(A_PAUSE); break;
      case SDL_SCANCODE_Q: out.push_back(A_QUIT); break;
      case SDL_SCANCODE_M: out.push_back(A_MUTE); break;
      case SDL_SCANCODE_R: out.push_back(A_REPEAT); break;
      default: break;
    }
  }
  static void padActs(int b, vector<Act> &out) {
    switch (b) {
      case SDL_CONTROLLER_BUTTON_DPAD_LEFT: out.push_back(A_LEFT); break;
      case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: out.push_back(A_RIGHT); break;
      case SDL_CONTROLLER_BUTTON_DPAD_UP: out.push_back(A_UP); break;
      case SDL_CONTROLLER_BUTTON_DPAD_DOWN: out.push_back(A_DOWN); break;
      case SDL_CONTROLLER_BUTTON_A: out.push_back(A_SPECIAL); out.push_back(A_CONFIRM); break;
      case SDL_CONTROLLER_BUTTON_X: out.push_back(A_SPECIAL); break;
      case SDL_CONTROLLER_BUTTON_Y: out.push_back(A_SPECIAL); out.push_back(A_REPEAT); break;
      case SDL_CONTROLLER_BUTTON_B: out.push_back(A_FOCUS); out.push_back(A_BACK); break;
      case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: out.push_back(A_FOCUS); break;
      case SDL_CONTROLLER_BUTTON_START: out.push_back(A_PAUSE); out.push_back(A_CONFIRM); break;
      default: break;
    }
  }
  void pointerDown(int64_t id, double lx, double ly) {
    ptrs[id] = PtrState{lx, ly, lx, ly, 0, SDL_GetTicks(), false};
    events.push_back({0, id, lx, ly, (int)ptrs.size()});
  }
  void pointerMove(int64_t id, double lx, double ly) {
    auto it = ptrs.find(id);
    if (it == ptrs.end()) return;
    PtrState &st = it->second;
    double dx = lx - st.x, dy = ly - st.y;
    st.moved += std::fabs(dx) + std::fabs(dy);
    st.x = lx; st.y = ly;
    if (!st.btn) { dragX += dx; dragY += dy; }
  }
  void pointerUp(int64_t id) {
    auto it = ptrs.find(id);
    if (it == ptrs.end()) return;
    PtrState st = it->second;
    ptrs.erase(it);
    if (st.moved < 10 && SDL_GetTicks() - st.t < 500) events.push_back({1, id, st.sx, st.sy, 0});
  }
  void handle(const SDL_Event &e) {
    vector<Act> acts;
    switch (e.type) {
      case SDL_KEYDOWN:
        usingTouch = false;
        keyDown[e.key.keysym.scancode] = true;
        if (!e.key.repeat) { keyActs(e.key.keysym.scancode, acts); for (Act a : acts) edge[a] = true; }
        break;
      case SDL_KEYUP:
        keyDown[e.key.keysym.scancode] = false;
        break;
      case SDL_CONTROLLERDEVICEADDED:
        if (!pad) pad = SDL_GameControllerOpen(e.cdevice.which);
        break;
      case SDL_CONTROLLERDEVICEREMOVED:
        if (pad && e.cdevice.which == SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(pad))) { SDL_GameControllerClose(pad); pad = nullptr; }
        break;
      case SDL_CONTROLLERBUTTONDOWN:
        usingTouch = false;
        padActs(e.cbutton.button, acts);
        for (Act a : acts) edge[a] = true;
        break;
      case SDL_MOUSEBUTTONDOWN: {
        if (e.button.which == SDL_TOUCH_MOUSEID || e.button.button != SDL_BUTTON_LEFT) break;
        double x, y; View.toLogical(e.button.x, e.button.y, x, y);
        pointerDown(-1, x, y);
        break;
      }
      case SDL_MOUSEMOTION: {
        if (e.motion.which == SDL_TOUCH_MOUSEID) break;
        double x, y; View.toLogical(e.motion.x, e.motion.y, x, y);
        pointerMove(-1, x, y);
        break;
      }
      case SDL_MOUSEBUTTONUP:
        if (e.button.which == SDL_TOUCH_MOUSEID || e.button.button != SDL_BUTTON_LEFT) break;
        pointerUp(-1);
        break;
      case SDL_FINGERDOWN: case SDL_FINGERMOTION: case SDL_FINGERUP: {
        usingTouch = true;
        double x, y; View.toLogical(e.tfinger.x * View.winW, e.tfinger.y * View.winH, x, y);
        int64_t id = (int64_t)e.tfinger.fingerId + 1000;
        if (e.type == SDL_FINGERDOWN) pointerDown(id, x, y);
        else if (e.type == SDL_FINGERMOTION) pointerMove(id, x, y);
        else pointerUp(id);
        break;
      }
      default: break;
    }
  }
  void pollPad() {
    for (bool &b : padHeld) b = false;
    stickX = stickY = 0;
    if (!pad) return;
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++) {
      if (!SDL_GameControllerGetButton(pad, SDL_GameControllerButton(b))) continue;
      vector<Act> acts; padActs(b, acts);
      for (Act a : acts) padHeld[a] = true;
    }
    double ax = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTX) / 32767.0;
    double ay = SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0;
    if (std::hypot(ax, ay) > 0.25) { stickX = ax; stickY = ay; }
    if (SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 12000 ||
        SDL_GameControllerGetAxis(pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 12000) padHeld[A_FOCUS] = true;
    // stick acts as a d-pad for menus
    static bool prevL = false, prevR = false, prevU = false, prevD = false;
    bool l = ax < -0.5, r = ax > 0.5, u = ay < -0.5, d = ay > 0.5;
    if (l && !prevL) edge[A_LEFT] = true;
    if (r && !prevR) edge[A_RIGHT] = true;
    if (u && !prevU) edge[A_UP] = true;
    if (d && !prevD) edge[A_DOWN] = true;
    prevL = l; prevR = r; prevU = u; prevD = d;
  }
  bool held(Act a) const {
    if (padHeld[a]) return true;
    const bool *k = keyDown;
    switch (a) {
      case A_LEFT: return k[SDL_SCANCODE_LEFT] || k[SDL_SCANCODE_A];
      case A_RIGHT: return k[SDL_SCANCODE_RIGHT] || k[SDL_SCANCODE_D];
      case A_UP: return k[SDL_SCANCODE_UP] || k[SDL_SCANCODE_W];
      case A_DOWN: return k[SDL_SCANCODE_DOWN] || k[SDL_SCANCODE_S];
      case A_FOCUS: return k[SDL_SCANCODE_LSHIFT] || k[SDL_SCANCODE_RSHIFT];
      default: return false;
    }
  }
  void releaseAll() { std::fill(std::begin(keyDown), std::end(keyDown), false); ptrs.clear(); dragX = dragY = 0; }
  bool pressed(Act a) const { return edge[a]; }
  // Screen-space direction from keys/dpad/stick, length <= 1.
  void axis(double &x, double &y) const {
    if (stickX != 0 || stickY != 0) {
      double l = std::hypot(stickX, stickY);
      x = l > 1 ? stickX / l : stickX; y = l > 1 ? stickY / l : stickY;
      return;
    }
    x = (held(A_RIGHT) ? 1 : 0) - (held(A_LEFT) ? 1 : 0);
    y = (held(A_DOWN) ? 1 : 0) - (held(A_UP) ? 1 : 0);
    if (x != 0 && y != 0) { x *= M_SQRT1_2; y *= M_SQRT1_2; }
  }
  void takeDrag(double &x, double &y) { x = dragX; y = dragY; dragX = dragY = 0; }
  void markButton(int64_t id) { auto it = ptrs.find(id); if (it != ptrs.end()) it->second.btn = true; }
  void endStep() { for (bool &b : edge) b = false; events.clear(); }
} Input;

