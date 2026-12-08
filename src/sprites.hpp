// Sprite sheet (hand-drawn pixel maps), procedural bullets, boss art and stage backgrounds.
#pragma once
#include "core.hpp"

struct SprSheet {
  Spr nova, luma, zap;
  Spr shotNova, shotLuma, starLuma, shotZap, refl;
  Spr gems[4], coin, power;
  Spr zippy, copycat, shell, magnet, minelayer, boo, booShy, rammer, pinata;
  Spr taffy, twin, echo;
  Spr notes[4], crystals[4];
  Spr gumball, maestro, queen, queenFake, shard;
} SPR;

static Spr gemSpr(char c, char d) {
  return makeSprite({"..c..", ".c7c.", "cc7cd", ".cdd.", "..d.."}, {{'c', c}, {'d', d}});
}
static Spr maskSpr(vector<string> rows, char c) {
  for (auto &r : rows) for (auto &ch : r) { if (ch == 'x') ch = c; else if (ch == 'w') ch = '7'; }
  return makeSprite(rows);
}

static void buildBossSprites() {
  // Gumball Grande: glass dome full of gumballs on a red candy base
  SPR.gumball = bake(48, 56, [](Canvas &x) {
    cvCircle(x, 24, 20, 19, PAL('6'));
    cvCircle(x, 24, 20, 18, PAL('1'));
    Mulberry r(3);
    const char cols[] = {'8', 'a', 'b', 'c', 'e', '9', 'd'};
    for (int i = 0; i < 34; i++) {
      double a = r() * TAU, d = std::sqrt(r()) * 14;
      cvCircle(x, 24 + std::cos(a) * d, 23 + std::sin(a) * d * 0.8, 2, PAL(cols[int(r() * 7)]));
    }
    x.fill(12, 9, 3, 1, PAL('7')); x.fill(10, 11, 2, 4, PAL('7')); x.fill(11, 10, 1, 1, PAL('7'));
    x.fill(19, 0, 10, 3, PAL('8')); x.fill(19, 2, 10, 1, PAL('2'));
    x.fill(6, 36, 36, 18, PAL('2'));
    x.fill(7, 36, 34, 16, PAL('8'));
    x.fill(8, 37, 32, 2, PAL('e'));
    x.fill(16, 41, 16, 7, PAL('a'));
    x.fill(17, 42, 14, 5, PAL('9'));
    x.fill(22, 43, 4, 3, PAL('0'));
    x.fill(35, 42, 3, 5, PAL('6')); x.fill(36, 43, 1, 3, PAL('0'));
    x.fill(9, 49, 2, 2, PAL('7')); x.fill(37, 49, 2, 2, PAL('7'));
    x.fill(10, 52, 6, 4, PAL('5')); x.fill(32, 52, 6, 4, PAL('5'));
  });
  // Maestro: tuxedo conductor with wild white hair
  SPR.maestro = bake(44, 44, [](Canvas &x) {
    x.fill(8, 18, 28, 20, PAL('1')); x.fill(4, 30, 6, 12, PAL('1')); x.fill(34, 30, 6, 12, PAL('1'));
    x.fill(10, 18, 24, 18, PAL('0'));
    x.fill(18, 18, 8, 16, PAL('7'));
    x.fill(17, 19, 4, 3, PAL('8')); x.fill(23, 19, 4, 3, PAL('8')); x.fill(21, 20, 2, 1, PAL('8'));
    x.fill(21, 24, 2, 1, PAL('5')); x.fill(21, 28, 2, 1, PAL('5')); x.fill(21, 32, 2, 1, PAL('5'));
    cvCircle(x, 22, 10, 9, PAL('6'));
    cvCircle(x, 15, 7, 4, PAL('7')); cvCircle(x, 29, 7, 4, PAL('7')); cvCircle(x, 22, 4, 4, PAL('7'));
    cvCircle(x, 22, 11, 6, PAL('f'));
    x.fill(19, 10, 2, 2, PAL('0')); x.fill(24, 10, 2, 2, PAL('0'));
    x.fill(17, 14, 10, 2, PAL('7')); x.fill(19, 15, 6, 1, PAL('4'));
    x.fill(16, 12, 2, 1, PAL('e')); x.fill(27, 12, 2, 1, PAL('e'));
    x.fill(4, 40, 6, 3, PAL('a')); x.fill(34, 40, 6, 3, PAL('a'));
  });
  // Queen Mirra: crystal queen; fakes carry the heart on the mirrored side
  auto queen = [](bool fake) {
    return bake(40, 44, [fake](Canvas &x) {
      x.fill(4, 16, 32, 22, PAL('2')); x.fill(2, 30, 36, 8, PAL('2'));
      x.fill(6, 18, 28, 18, PAL('d'));
      for (int j = 0; j < 22; j++) {
        int w = j < 11 ? j : 21 - j;
        x.fill(20 - w, 14 + j, w * 2, 1, PAL(j < 8 ? '7' : j < 15 ? 'c' : '1'));
      }
      x.fill(16, 20, 2, 6, PAL('7'));
      cvCircle(x, 20, 9, 6, PAL('f'));
      x.fill(17, 9, 2, 2, PAL('0')); x.fill(22, 9, 2, 2, PAL('0'));
      x.fill(19, 13, 2, 1, PAL('8'));
      x.fill(13, 5, 2, 10, PAL('c')); x.fill(25, 5, 2, 10, PAL('c'));
      x.fill(14, 2, 12, 3, PAL('a')); x.fill(14, 0, 2, 2, PAL('a')); x.fill(19, 0, 2, 2, PAL('a')); x.fill(24, 0, 2, 2, PAL('a'));
      x.fill(19, 2, 2, 2, PAL('8'));
      int hx = fake ? 28 : 7;
      Col c = PAL('8');
      x.fill(hx, 22, 2, 2, c); x.fill(hx + 3, 22, 2, 2, c); x.fill(hx, 24, 5, 2, c); x.fill(hx + 1, 26, 3, 1, c); x.fill(hx + 2, 27, 1, 1, c);
    });
  };
  SPR.queen = queen(false);
  SPR.queenFake = queen(true);
  SPR.shard = bake(9, 13, [](Canvas &x) {
    for (int j = 0; j < 13; j++) {
      double w = j < 6 ? j / 1.5 + 1 : (12 - j) / 1.5 + 1;
      x.fill(jr(4.5 - w), j, jr(w * 2), 1, PAL(j < 4 ? '7' : 'c'));
    }
    x.fill(3, 3, 1, 6, PAL('7'));
  });
}

void buildSprites() {
  // ---- Pilots (facing forward / up) ----
  SPR.nova = makeSprite(sym({"......7", ".....87", ".....8c", ".....8c", "....88c", "..6.887", "..68887", ".668887",
                             "6888287", "8882287", "88..288", "8...2.8"}));
  SPR.luma = makeSprite(sym({"......c", ".....c7", ".....c7", "....cc1", "....c71", "..cc777", ".c7cc77", "c77c1c7",
                             "c7cc1cc", ".cc.1cc", "..c..dc", ".....d."}));
  SPR.zap = makeSprite(sym({"......a", "......a", ".....9a", ".....97", "....997", "a...9a7", "a..99a7", "9a999a7",
                            "99a9a99", ".9.9a95", ".5..955", "......5"}));
  // ---- Player shots ----
  SPR.shotNova = makeSprite({".e.", "e7e", "e7e", "8e8", ".8."});
  SPR.shotLuma = makeSprite({".c.", "c7c", "c7c", ".c.", ".1."});
  SPR.starLuma = makeSprite({"..c..", ".c7c.", "c777c", ".c7c.", "..c.."});
  SPR.shotZap = makeSprite({".7.", ".7.", "a7a", "a7a", "a7a", "a7a", ".a.", ".a.", ".9."});
  SPR.refl = makeSprite({".eee.", "e777e", "e777e", "e777e", ".eee."});
  // ---- Items ----
  SPR.gems[0] = gemSpr('c', '1'); SPR.gems[1] = gemSpr('e', '2'); SPR.gems[2] = gemSpr('b', '3'); SPR.gems[3] = gemSpr('a', '9');
  SPR.coin = makeSprite({".aaa.", "a9a7a", "a9aaa", "a999a", ".aaa."});
  SPR.power = makeSprite({".88888.", "8877788", "8878878", "8877788", "8878888", "8878888", ".88888."});
  // ---- Enemies (facing the player = down) ----
  SPR.zippy = makeSprite(sym({"e....", ".e.aa", "..aa0", "7eaaa", "77a00", "7eaaa", "..a00", "...aa", "....8"}));
  SPR.copycat = makeSprite(sym({".d.....", ".dd....", ".ded...", ".dddddd", "ddddddd", "dd70ddd", "dd00ddd", "dddddde",
                                "dddd6d6", ".dddddd", "..d6d6d", "...d.d."}));
  SPR.shell = makeSprite(sym({"...333", "..3bb3", ".3b33b", "3b3bb3", "3bb3bb", "3b3bb3", ".3bbbb", "..f0ff", "..ffff", "...ff."}));
  SPR.magnet = makeSprite(sym({"....888", "..88888", ".888222", ".882...", "882....", "882....", "882....", "882....",
                               "666....", "777....", "666...."}));
  SPR.minelayer = makeSprite(sym({"...5555", ".555666", "5566677", "55666c6", "5555555", ".8.5.55", "...5..0"}));
  vector<string> booBase = {"...7777", ".777777", "7777777", "7700777", "7700777", "7777777",
                            "7777888", "7777787", "7777777", "7777777", "77.77.7", "7...7.."};
  SPR.boo = makeSprite(sym(booBase));
  vector<string> shy = booBase;
  shy[3] = "7766667"; shy[4] = "7666667"; shy[5] = "7e77777"; shy[6] = "7777777"; shy[7] = "7777787";
  SPR.booShy = makeSprite(sym(shy));
  SPR.rammer = makeSprite(sym({"...4444", "..44444", ".444999", "4449999", "4490999", "4499999", "7.49999", "77.4999",
                               ".77.999", "..7..ff", "....ff0"}));
  SPR.pinata = makeSprite(sym({".e......", ".ee.....", ".eee....", "..eeeeee", "..e07eee", "..eeeeee", "..aaaaaa",
                               "..aa0aaa", ".ccccccc", "bbbbbbbb", "99999999", ".e.e.e.e", "e.e.e.e."}));
  SPR.taffy = makeSprite({"...e....e...", "..ee....ee..", ".e7e2222e7e.", "e77e8888e77e", "eee887788eee",
                           ".288eeee882.", "..28700782..", "..28eeee82..", "...288882..."});
  SPR.twin = makeSprite({"....333....", "..33bbb33..", ".3b77777b3.", "3b7700077b3", "3b70aaa07b3",
                          "3b70aaa07b3", ".3b70007b3.", "..33bbb33..", "...3b3b3..."});
  SPR.echo = makeSprite({"......9......", ".....9a9.....", "....9aaa9....", "...9a7a7a9...", "...9a0a0a9...",
                          "..49aaaaa94..", ".49aa999aa94.", "49aaaaaaaaa94", ".44444944444.", ".....9a9....."});
  // ---- Bullet shapes with custom silhouettes ----
  const char nc[4] = {'a', 'e', 'c', 'b'}, cc[4] = {'c', 'e', 'd', 'a'};
  for (int i = 0; i < 4; i++) {
    SPR.notes[i] = maskSpr({"...x.", "...xx", "...x.", "...x.", ".xxx.", "xwwx.", ".xx.."}, nc[i]);
    SPR.crystals[i] = maskSpr({"...x...", "..xwx..", ".xwwwx.", "xwwwwwx", ".xwwwx.", "..xwx..", "...x..."}, cc[i]);
  }
  buildBossSprites();
}

// Round shmup bullets: dark outline, colored rim, white core. size: s(2) m(3) l(5) x(7)
inline int BR(char sz) { return sz == 's' ? 2 : sz == 'm' ? 3 : sz == 'l' ? 5 : sz == 'x' ? 7 : 0; }
const Spr *bulletSpr(char size, char col) {
  static std::map<int, Spr> cache;
  int k = size * 256 + col;
  auto it = cache.find(k);
  if (it != cache.end()) return &it->second;
  int r = BR(size), d = r * 2 + 3, m = r + 1;
  Spr s = bake(d, d, [&](Canvas &x) {
    cvCircle(x, m, m, r + 1, rgba(0, 0, 0, 0.75));
    cvCircle(x, m, m, r, PAL(col));
    cvCircle(x, m, m, r >= 3 ? r - 1.4 : 1, PAL('7'));
    if (r >= 5) cvCircle(x, m - 1, m - 1, 1, hexc(0xffffff));
  });
  return &(cache[k] = s);
}

// Clone sprite (player ship flipped, tinted) for the Doppelganger.
Spr cloneSprite(const Spr &s) {
  Canvas c(s.w, s.h);
  for (int y = 0; y < s.h; y++)
    for (int x = 0; x < s.w; x++) {
      Col p = s.cpu.px[size_t((s.h - 1 - y) * s.w + x)];
      if (!p.a) continue;
      p.r = uint8_t(p.r * 0.45 + 126 * 0.55); p.g = uint8_t(p.g * 0.45 + 37 * 0.55); p.b = uint8_t(p.b * 0.45 + 83 * 0.55);
      c.px[size_t(y * s.w + x)] = p;
    }
  return makeSpr(c);
}

// ---- Backgrounds: one seamless vertical tile per stage ----
struct Star { double x, y, speed, startY; };
struct BGT {
  SDL_Texture *tiles[3] = {};
  vector<Star> stars;
  double y = 0;

  static void wrapCircle(Canvas &x, double cx, double cy, double r, Col c) {
    cvCircle(x, cx, cy, r, c); cvCircle(x, cx, cy - H, r, c); cvCircle(x, cx, cy + H, r, c);
  }
  static Canvas candy() {
    Canvas x(W, H); Mulberry r(1);
    x.fill(0, 0, W, H, hexc(0x18132c));
    for (int i = 0; i < 8; i++)
      wrapCircle(x, r() * W, r() * H, 12 + r() * 26, hexc(i % 3 ? 0x251938 : 0x301c3c));
    return x;
  }
  static Canvas concert() {
    Canvas x(W, H); Mulberry r(2);
    x.fill(0, 0, W, H, PAL('1'));
    for (int i = 0; i < 9; i++) {
      double cx = r() * W, cy = r() * H;
      for (int k = 0; k < 5; k++) wrapCircle(x, cx + (k - 2) * 8, cy + (k % 2) * 3, 7 + r() * 5, hexc(0x3b3f6e));
      for (int k = 0; k < 5; k++) wrapCircle(x, cx + (k - 2) * 8, cy + (k % 2) * 3 - 2, 5 + r() * 3, hexc(0x4d5486));
    }
    for (int s = 0; s < 4; s++) {
      int y0 = 30 + s * 80;
      for (int l = 0; l < 5; l++) x.fill(0, y0 + l * 4, W, 1, hexc(0x2f3866));
      for (int n = 0; n < 6; n++) {
        int nx = int(12 + n * 28 + r() * 8), ny = y0 + int(r() * 5) * 2;
        x.fill(nx, ny, 3, 2, PAL('d')); x.fill(nx + 2, ny - 6, 1, 6, PAL('d'));
      }
    }
    for (int i = 0; i < 25; i++) x.put(int(r() * W), int(r() * H), hexc(0x353653));
    return x;
  }
  static Canvas crystal() {
    Canvas x(W, H); Mulberry r(3);
    x.fill(0, 0, W, H, hexc(0x0a1030));
    for (int i = 0; i < W; i += 20) x.fill(i, 0, 1, H, hexc(0x16224a));
    for (int j = 0; j < H; j += 20) x.fill(0, j, W, 1, hexc(0x16224a));
    for (int i = 0; i < 16; i++) {
      double cx = r() * W, cy = r() * H, h = 8 + r() * 22, w = 3 + r() * 6;
      for (int oy : {0, -H, H})
        for (int j = 0; j < int(h); j++) {
          int ww = jr(w * (1 - std::fabs(j - h / 2) / (h / 2)));
          x.fill(jr(cx - ww), jr(cy + j + oy), ww * 2 + 1, 1, hexc(j < h / 2 ? 0x2a5a8a : 0x1d3d6a));
          x.fill(jr(cx - ww), jr(cy + j + oy), 1, 1, hexc(0x5fa8d8));
        }
    }
    return x;
  }
  void build() {
    tiles[0] = texFrom(candy()); tiles[1] = texFrom(concert()); tiles[2] = texFrom(crystal());
    Mulberry r(4);
    for (int i = 0; i < 28; i++) {
      double x = r() * W, sy = r() * H;
      stars.push_back({x, sy, 0.3 + 0.8 * r(), sy});
    }
  }
  void reset() { y = 0; for (auto &s : stars) s.y = s.startY; }
  void update(double speed) {
    y = std::fmod(y + speed * 0.35, H);
    for (auto &s : stars) { s.y += s.speed * speed; if (s.y >= H) s.y -= H; }
  }
  void draw(int stage) {
    SDL_Texture *t = tiles[std::clamp(stage, 0, 2)];
    int oy = int(std::floor(y));
    SDL_Rect a{0, oy - H, W, H}, b{0, oy, W, H};
    SDL_RenderCopy(R, t, nullptr, &a); SDL_RenderCopy(R, t, nullptr, &b);
    fillRect(0, 0, W, H, rgba(5, 8, 20, 0.52));
    for (auto &s : stars) fillRect(jr(s.x), jr(s.y), 1, 1, hexc(0x47405a));
  }
} BG;
