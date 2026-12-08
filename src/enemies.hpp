// Enemies: every type has one readable, exploitable gimmick.
#pragma once
#include "game.hpp"

// ---------- Enemy base ----------
void Enemy::step() {
  t++;
  if (flash > 0) flash--;
  update();
  if (!entered && y > 0 && y < H && x > 0 && x < W) entered = true;
  if (cull && entered && !dead && (y > H + 24 || y < -40 || x < -40 || x > W + 40)) { dead = true; escaped = true; }
}
void Enemy::update() { x += vx; y += vy; }
int Enemy::onShot(Shot &s) { damage(s.dmg); return R_HIT; }
void Enemy::damage(double d) {
  if (dead) return;
  hp -= d; flash = 3;
  sfx("hit");
  if (hp <= 0) kill();
}
void Enemy::kill() {
  if (dead) return;
  dead = true; killed = true;
  addScore(score);
  explode(x, y, 4 + int(r) / 2, boomCols, 1.8, false);
  dropGems(x, y, gems);
  G->p.meter = std::min(100.0, G->p.meter + 1.5);
  sfx("boom");
  onDeath();
}
void Enemy::draw() { if (spr) drawSpr(*spr, x, y, flash > 0); }
// Move in to `ty`, hang around for `stay` frames, then leave the way it came.
void Enemy::hover(double ty, int stay, double k) {
  if (t < stay) y += (ty - y) * k; else y -= 1.3;
}

// ---------- Movement paths for chain enemies ----------
using Path = std::function<bool(int, double &, double &)>;  // false = path finished
Path bez(std::array<double, 8> p, int frames) {
  return [p, frames](int tt, double &x, double &y) {
    if (tt > frames) return false;
    double t = double(tt) / frames, u = 1 - t, a = u * u * u, b = 3 * u * u * t, c = 3 * u * t * t, d = t * t * t;
    x = a * p[0] + b * p[2] + c * p[4] + d * p[6];
    y = a * p[1] + b * p[3] + c * p[5] + d * p[7];
    return true;
  };
}
namespace Paths {
Path snake(double x0, double amp = 24, double spd = 1.5, double f = 0.05) {
  return [=](int tt, double &x, double &y) {
    y = -10 + tt * spd;
    x = x0 + std::sin(tt * f) * amp;
    return y <= H + 12;
  };
}
Path swoop(bool left, double depth = 200, int dur = 250) {
  double a = left ? -10 : W + 10, b = left ? W + 10 : -10, c1 = left ? 30 : W - 30, c2 = left ? W - 30 : 30;
  return bez({a, -10, c1, depth * 1.33, c2, depth * 1.33, b, -10}, dur);
}
Path loop(double x0, double R = 28) {
  int dir = x0 < W / 2.0 ? 1 : -1;
  double cx = x0 + R * dir, cy = 120;
  return [=](int tt, double &x, double &y) {
    if (tt < 60) { x = x0; y = -12 + tt * 2.2; return true; }
    int k = tt - 60;
    if (k < 100) {
      double s = k / 100.0 * TAU, a = dir > 0 ? PI - s : s;
      x = cx + std::cos(a) * R; y = cy + std::sin(a) * R;
      return true;
    }
    x = x0; y = cy + (k - 100) * 2.2;
    return y <= H + 12;
  };
}
}  // namespace Paths

// ---------- ZIPPY: chain popcorn. Kill the whole chain -> power-up ----------
enum class ZippyFire { Opportunistic, LeadVolley, Silent };
struct Zippy : Enemy {
  Path path; int delay, chain, cd; ZippyFire fire;
  Zippy(const Path &p, int d, int c, ZippyFire fire_)
      : Enemy(-99, -99), path(p), delay(d), chain(c),
        cd(fire_ == ZippyFire::Opportunistic ? rndi(80, 240) : 0), fire(fire_) {
    hp = G->stage < 2 ? (delay == 0 ? 13 : 6) : 3;
    r = 5; score = 60; gems = 1; spr = &SPR.zippy; cull = false; tip = "zippy"; hittable = false;
  }
  void update() override {
    int tt = t - delay;
    if (tt < 0) return;
    double nx, ny;
    if (!path(tt, nx, ny)) { dead = true; G->chains[chain].broken = true; return; }
    hittable = true;
    x = nx; y = ny;
    if (fire == ZippyFire::LeadVolley) {
      if (delay == 0 && tt == 18 && canFire(*this)) fanShot(x, y, aim(*this), 3, 0.19, 1.9, 's', 'e');
    } else if (fire == ZippyFire::Opportunistic && --cd <= 0) {
      cd = int(rndi(140, 260) / DIFF());
      if (canFire(*this) && rnd() < 0.5) shoot(x, y, aim(*this), 1.4, 's', 'a');
    }
  }
  void onDeath() override {
    Chain &c = G->chains[chain];
    if (++c.killed == c.n && !c.broken) {
      addScore(300.0 * c.n);
      popText(x, y - 18, "CHAIN BONUS!", 'b', 70);
      dropPower(x, y);
      sfx("power");
    }
  }
  void draw() override {
    if (!hittable) return;
    double row = y + (t % 8 < 4 ? 0 : 1);
    drawSpr(*spr, x, row, flash > 0);
    if (hp > 6 * difficulty().toughness) {
      fillRect(jr(x) - 6, jr(row) - 2, 2, 4, PAL('c'));
      fillRect(jr(x) + 5, jr(row) - 2, 2, 4, PAL('c'));
    }
  }
};
template <class T = Zippy, class F> void formation(int n, int gap, ZippyFire fire, F pathFor) {
  int id = ++G->chainId;
  G->chains[id] = Chain{n, 0, false};
  for (int i = 0; i < n; i++) spawn(make_shared<T>(pathFor(i), i * gap, id, fire));
}
void chain(int n, Path path, int gap = 10, bool opening = false) {
  formation(n + difficulty().chainExtra, gap, opening ? ZippyFire::LeadVolley : ZippyFire::Opportunistic,
            [&](int) -> const Path & { return path; });
}

// ---------- PUFFER: swells up over time. Pop it = gems, let it pop = bullet ring ----------
struct Puffer : Enemy {
  double ty, hx; int fuse = 0, maxFuse;
  Puffer(double x_, double ty_ = rnd(60, 130)) : Enemy(x_, -12), ty(ty_), hx(x_), maxFuse(G->stage < 2 ? 218 : 280) {
    hp = G->stage < 2 ? 34 : 16; r = 6; score = 300; gems = 0; tip = "puffer"; boomCols = {'a', '9', 'e', 'b', 'c'};
  }
  void update() override {
    y += (ty - y) * 0.03 + 0.12;
    x = hx + std::sin(t * 0.03) * 8;
    fuse++;
    r = 6 + 7.0 * fuse / maxFuse;
    if (fuse >= maxFuse) selfPop();
  }
  int onShot(Shot &s) override { y -= 0.3; return Enemy::onShot(s); }
  void selfPop() {
    dead = true;
    explode(x, y, 20, {'8', '9', 'a'}, 2.5);
    sfx("pop");
    if (canFire(*this)) {
      ringShot(x, y, jr(16 * DIFF()), 1.5, rnd(TAU), 's', '8');
      ringShot(x, y, 10, 0.9, rnd(TAU), 'm', '9');
    }
  }
  void onDeath() override { dropGems(x, y, 8); sfx("pop"); }
  void draw() override {
    double f = double(fuse) / maxFuse;
    int rr = jr(r);
    bool warn = f > 0.78 && t % 8 < 3;
    char col = flash || warn ? '7' : f < 0.45 ? 'a' : f < 0.75 ? '9' : '8';
    for (int i = 0; i < 8; i++) {
      double a = i / 8.0 * TAU + t * 0.02;
      fillRect(jr(x + std::cos(a) * (rr + 2)) - 1, jr(y + std::sin(a) * (rr + 2)) - 1, 2, 2, PAL('4'));
    }
    pxCircle(x, y, rr, PAL(col == '7' ? '7' : '4'));
    pxCircle(x, y, rr - 1, PAL(col));
    fillRect(jr(x - rr / 2.0), jr(y - rr / 2.0), 2, 2, PAL('7'));
    fillRect(jr(x - 3), jr(y), 1, 2, PAL('0')); fillRect(jr(x + 2), jr(y), 1, 2, PAL('0'));
    fillRect(jr(x - 1), jr(y + 3), 2, 1 + (f > 0.5 ? 1 : 0), PAL('0'));
    fillRect(jr(x - 5), jr(y + 2), 2, 1, PAL('e')); fillRect(jr(x + 3), jr(y + 2), 2, 1, PAL('e'));
  }
};

// ---------- DICEY: rolls its attack. Kill it while it shows a 6 for x6 score ----------
struct Dicey : Enemy {
  double ty, hx; int face, cyc = 0, roll = 36;
  Dicey(double x_, double ty_ = rnd(50, 110)) : Enemy(x_, -14), ty(ty_), hx(x_), face(rndi(1, 6)) {
    hp = G->stage < 2 ? 62 : 50; r = 8; score = 200; gems = 2; tip = "dicey";
  }
  void update() override {
    hover(ty, 660);
    x = clampd(hx + std::sin(t * 0.02) * 16, 10, W - 10);
    if (++cyc == 90) roll = 27;
    if (roll > 0) {
      roll--;
      if (roll % 3 == 0) { face = rndi(1, 6); sfx("dice", face); }
      if (roll == 0) { cyc = 0; fire(); }
    }
  }
  int onShot(Shot &s) override { return roll > 0 ? R_BLOCK : Enemy::onShot(s); }
  void fire() {
    if (!canFire(*this)) return;
    fanShot(x, y, aim(*this), face, 0.24, 1.6, 'm', 'c');
    if (face == 6) ringShot(x, y, 14, 1.15, rnd(TAU), 's', '8');
  }
  void kill() override {
    if (dead) return;
    score = 200 * face; gems = face * 2;
    popText(x, y - 22, face == 6 ? "JACKPOT X6!" : "X" + std::to_string(face), face == 6 ? 'a' : '7', 70);
    if (face == 6) { dropGems(x, y, 12, IT_COIN); sfx("extend"); }
    Enemy::kill();
  }
  void draw() override {
    int ix = jr(x), iy = jr(y);
    int sq = roll > 0 ? jr(std::fabs(std::sin(roll * 0.6)) * 4) : 0, hw = 7 - sq, hh = 7;
    fillRect(ix - hw, iy - hh + 1, hw * 2 + 1, hh * 2 + 1, PAL('5'));
    fillRect(ix - hw, iy - hh, hw * 2 + 1, hh * 2 + 1, PAL(flash ? 'a' : roll > 0 ? 'c' : '7'));
    fillRect(ix - hw, iy + hh - 2, hw * 2 + 1, 2, PAL('6'));
    if (sq > 1) return;
    static const int P[7][6][2] = {{}, {{0, 0}}, {{-1, -1}, {1, 1}}, {{-1, -1}, {0, 0}, {1, 1}},
                                   {{-1, -1}, {1, -1}, {-1, 1}, {1, 1}}, {{-1, -1}, {1, -1}, {0, 0}, {-1, 1}, {1, 1}},
                                   {{-1, -1}, {1, -1}, {-1, 0}, {1, 0}, {-1, 1}, {1, 1}}};
    Col pc = PAL(face == 1 || face == 6 ? '8' : '0');
    for (int k = 0; k < face; k++) fillRect(ix + P[face][k][0] * 4 - 1, iy + P[face][k][1] * 4 - 2, 2, 2, pc);
  }
};

// ---------- PINATA: harmless coin bag that dodges; every hit spills coins ----------
struct Pinata : Enemy {
  int dir;
  explicit Pinata(bool fromLeft) : Enemy(fromLeft ? -12 : W + 12, 70), dir(fromLeft ? 1 : -1) {
    hp = 70; r = 9; score = 1000; gems = 0; contact = false; cull = false; tip = "pinata"; spr = &SPR.pinata;
    boomCols = {'e', 'a', 'c', 'b', '9'};
  }
  void update() override {
    if (t < 560) {
      double tx = W / 2.0 + std::sin(t * 0.013) * 60 * dir;
      x += clampd(tx - x, -1.2, 1.2);
      y = 70 + std::sin(t * 0.05) * 12;
      for (auto &s : G->ps)
        if (s.y > y && s.y - y < 50 && std::fabs(s.x - x) < 12) { x += (x >= s.x ? 1 : -1) * 1.25; break; }
      x = clampd(x, 12, W - 12);
    } else {
      y -= 2.5;
      if (y < -30) dead = true;
    }
  }
  int onShot(Shot &s) override {
    if (rnd() < 0.45) G->items.push_back({IT_COIN, x, y, rnd(-2, 2), rnd(-2, 0)});
    return Enemy::onShot(s);
  }
  void onDeath() override { dropGems(x, y, 30, IT_COIN); popText(x, y - 14, "PINATA PARTY!", 'e', 90); sfx("coin"); }
  void draw() override { drawSpr(*spr, x + jr(std::sin(t * 0.2)), y, flash > 0); }
};

// ---------- MINELAYER + MINE: shoot mines for a friendly chain blast ----------
struct Mine : Enemy {
  int fuse = 240, chainT = 0;
  Mine(double x_, double y_) : Enemy(x_, y_) { hp = 1; r = 5; score = 50; gems = 1; vy = 0.3; noTarget = true; }
  bool isMine() const override { return true; }
  void update() override {
    y += vy;
    if (chainT > 0 && --chainT == 0) { kill(); return; }
    if (--fuse <= 0) blowEnemy();
  }
  void blowEnemy() {
    dead = true;
    explode(x, y, 12, {'8', '2', '5'}, 1.8);
    sfx("boom");
    if (canFire(*this)) ringShot(x, y, 10, 1.3, rnd(TAU), 's', '8');
  }
  void kill() override;
  void draw() override {
    int ix = jr(x), iy = jr(y);
    fillRect(ix - 1, iy - 6, 2, 12, PAL('5')); fillRect(ix - 6, iy - 1, 12, 2, PAL('5'));
    pxCircle(ix, iy, 4, PAL(flash ? '7' : '1'));
    pxCircle(ix, iy, 3, PAL('5'));
    int rate = fuse > 120 ? 30 : fuse > 60 ? 14 : 6;
    fillRect(ix - 1, iy - 1, 2, 2, PAL(t % rate < rate / 2 ? '8' : '2'));
  }
};
// Player-friendly explosion: hurts enemies, turns bullets into gems, chains mines.
void playerBlast(double x, double y, double R) {
  G->mineCombo = G->mineComboT > 0 ? G->mineCombo + 1 : 1;
  G->mineComboT = 50;
  addScore(100.0 * G->mineCombo);
  if (G->mineCombo > 1) popText(x, y - 10, "BOOM X" + std::to_string(G->mineCombo), '9', 50);
  explode(x, y, 26, {'a', '9', '7', '8'}, 3);
  G->rings.push_back({x, y, 4, 4.5, 12, 'a'});
  sfx("boom"); sfx("chain", G->mineCombo);
  G->shake = std::max(G->shake, 5.0);
  for (auto &b : G->eb) if (d2(b.x, b.y, x, y) < R * R) bulletToGem(b);
  forEnemies([&](EP &e) {
    if (e->dead || !e->hittable) return;
    double rr = R + e->r;
    if (d2(e->x, e->y, x, y) >= rr * rr) return;
    if (e->isMine()) { auto *m = static_cast<Mine *>(e.get()); if (!m->chainT) m->chainT = 6; }
    else e->damage(e->isBoss ? 25 : 20);
  });
}
void Mine::kill() {
  if (dead) return;
  dead = true; killed = true;
  playerBlast(x, y, 32);
}
struct Minelayer : Enemy {
  int drop = 20;
  bool laid = false;
  Minelayer(bool fromLeft, double y_) : Enemy(fromLeft ? -14 : W + 14, y_) {
    vx = fromLeft ? 0.8 : -0.8; hp = G->stage < 2 ? 40 : 26; r = 7; score = 300; gems = 3; tip = "minelayer"; spr = &SPR.minelayer;
  }
  void update() override {
    x += vx;
    y += std::sin(t * 0.05) * 0.2;
    if (x > 6 && x < W - 6 && --drop <= 0) {
      drop = 38;
      if (G->p.y - y > 70) layMine();
    }
  }
  void layMine() {
    spawn(make_shared<Mine>(x, y + 6));
    laid = true;
  }
  void onDeath() override {
    if (!laid && x > 0 && x < W && !bossDying()) layMine();
  }
};

// ---------- COPYCAT: bait the center-line shot, then punish its recovery ----------
struct Copycat : Enemy {
  double ty;
  int windup = 0, opening = 0;
  Copycat(double x_, double ty_ = rnd(40, 70)) : Enemy(x_, -12), ty(ty_) {
    hp = G->stage < 2 ? 60 : 40; r = 7; score = 600; gems = 4; spr = &SPR.copycat; tip = "copycat";
    noTarget = true;
  }
  void update() override {
    if (t >= 500) { y -= 1.5; opening = 0; noTarget = true; return; }
    y += (ty - y) * 0.04;
    if (windup > 0) {
      if (--windup == 0) {
        if (canFire(*this))
          for (int i = 0; i < 3; i++) shoot(x, y + 6, PI / 2, 2.2 + i * 0.4, 'm', 'd');
        opening = 72;
        sfx("tink");
      }
    } else if (opening > 0) {
      --opening;
    } else {
      x += clampd(W - G->p.x - x, -1.8, 1.8);
      if (std::fabs(x - G->p.x) < 10 && canFire(*this)) { windup = 26; sfx("tick", 1); }
    }
    noTarget = !opening;
  }
  int onShot(Shot &s) override { return opening ? Enemy::onShot(s) : R_BLOCK; }
  void draw() override {
    Enemy::draw();
    if (opening) {
      fillRect(jr(x) - 2, jr(y) - 10, 5, 2, PAL('a'));
    } else {
      pxRing(x, y, r + 3, PAL('c'), 4);
      if (windup)
        for (int yy = jr(y) + 14; yy < H; yy += 9)
          fillRect(jr(x), yy, 1, 3, withA(PAL('8'), windup < 9 ? 0.85 : 0.4));
    }
  }
};

// ---------- SPINSHELL: rotating shield; only the gap is vulnerable — and it fires out of the gap ----------
struct Spinshell : Enemy {
  double ty, ga = rnd(TAU), gapHalf = 0.95, spin = rnd() < 0.5 ? 0.024 : -0.024; int ting = 0;
  Spinshell(double x_, double ty_ = rnd(60, 110)) : Enemy(x_, -14), ty(ty_) {
    hp = 48; r = 9; score = 700; gems = 5; spr = &SPR.shell; tip = "shell";
  }
  void update() override {
    hover(ty, 680, 0.03);
    ga += spin;
    if (ting > 0) ting--;
    if (t % 6 == 0 && canFire(*this))
      shoot(x + std::cos(ga) * 10, y + std::sin(ga) * 10, ga + rnd(-0.12, 0.12), 1.5, 's', 'b');
  }
  int onShot(Shot &s) override {
    // Use the incoming side, not a fast shot's position after it crossed the gap.
    if (std::fabs(angDiff(angTo(x, y, s.x - s.vx, s.y - s.vy), ga)) > gapHalf) {
      ting = 3; sfx("tink"); return R_BLOCK;
    }
    return Enemy::onShot(s);
  }
  void draw() override {
    Enemy::draw();
    for (int i = 0; i < 30; i++) {
      double a = i / 30.0 * TAU;
      if (std::fabs(angDiff(a, ga)) <= gapHalf) continue;
      fillRect(jr(x + std::cos(a) * 12) - 1, jr(y + std::sin(a) * 12) - 1, 2, 2, PAL(ting ? '7' : i % 2 ? '3' : '6'));
    }
  }
};

// ---------- MAGNETRON: pulls you in and hoards bullets in orbit. Kill it -> every orbiting bullet becomes a gem ----------
struct Magnetron : Enemy {
  static constexpr int normalCharge = 18, bankCharge = 60;
  double ty;
  int cap = 0;
  const int coreCharge;
  Magnetron(double x_, double ty_ = rnd(70, 100), int charge = normalCharge)
      : Enemy(x_, -14), ty(ty_), coreCharge(charge) {
    hp = 90; r = 9; score = 800; gems = 4; spr = &SPR.magnet; tip = "magnet";
    noTarget = true;
  }
  bool charging() const { return cap < coreCharge; }
  int onShot(Shot &s) override { return charging() ? R_BLOCK : Enemy::onShot(s); }
  void update() override;
  void kill() override {
    if (dead) return;
    int n = 0;
    for (auto &b : G->eb) if (b.orbit.get() == this && !b.dead) { bulletToGem(b); n++; }
    if (n > 0) { addScore(n * 60.0); popText(x, y - 22, "JACKPOT X" + std::to_string(n), 'a', 90); sfx("extend"); }
    Enemy::kill();
  }
  void draw() override {
    for (int i = 0; i < 24; i++) {
      double a = i / 24.0 * TAU + t * 0.02;
      fillRect(jr(x + std::cos(a) * 60), jr(y + std::sin(a) * 60), 1, 1, PAL('2'));
    }
    Enemy::draw();
    if (charging()) {
      pxRing(x, y, r + 3, PAL('c'), 4);
      fillRect(jr(x) - 6, jr(y) - 15, 12, 2, PAL('5'));
      fillRect(jr(x) - 6, jr(y) - 15, 12 * cap / coreCharge, 2, PAL('c'));
    } else {
      fillRect(jr(x) - 1, jr(y) + 2, 2, 2, PAL('a'));
    }
  }
};
void Magnetron::update() {
  hover(ty, 700, 0.03);
  Player &p = G->p;
  if (!p.dead) {
    double dx = x - p.x, dy = y - p.y, d = std::hypot(dx, dy);
    if (d < 150 && d > 1) { double f = 0.55 * (1 - d / 150); p.pullX += dx / d * f; p.pullY += dy / d * f; }
  }
  const bool wasCharging = charging();
  EP self = shared_from_this();
  for (auto &b : G->eb) {
    if (b.orbit || b.dead || cap >= 80) continue;
    double dd = d2(b.x, b.y, x, y);
    if (dd < 60 * 60) { b.orbit = self; b.oa = angTo(x, y, b.x, b.y); b.orr = std::sqrt(dd); b.otr = rnd(18, 42); cap++; }
  }
  if (wasCharging && !charging()) {
    noTarget = false;
    popText(x, y - 20, "CORE OPEN!", 'a', 70);
    sfx("power");
  }
  if (t % 40 == 0 && t < 640 && y > 2) { ringShot(x, y, 6, 0.8, t * 0.1, 's', '8'); sfx("magnet"); }
}

// ---------- SPLITTER: big cell -> 2 medium -> 4 tiny ----------
struct Splitter : Enemy {
  int gen, cd;
  Splitter(double x_, double y_ = -12, int gen_ = 0, double vx_ = 0) : Enemy(x_, y_), gen(gen_), cd(rndi(40, 100)) {
    const double rs[3] = {10, 7, 4}, hs[3] = {22, 10, 3};
    const int sc[3] = {200, 150, 100}, gm[3] = {0, 1, 3};
    vx = vx_; r = rs[gen]; hp = hs[gen]; score = sc[gen]; gems = gm[gen]; tip = "splitter";
    vy = gen ? -0.6 : 0.45;
    boomCols = {'b', '3', '7'};
  }
  void update() override {
    if (gen) { vy = std::min(vy + 0.012, 0.75); vx *= 0.995; }
    x += vx; y += vy;
    if ((x < r && vx < 0) || (x > W - r && vx > 0)) vx = -vx;
    if (--cd <= 0) {
      const int base[3] = {90, 120, 9999};
      cd = int(base[gen] / DIFF());
      if (canFire(*this)) shoot(x, y, aim(*this), 1.5, 's', 'b');
    }
  }
  void onDeath() override {
    if (gen < 2) for (int s : {-1, 1}) spawn(make_shared<Splitter>(x + s * 3, y, gen + 1, s * 1.3));
  }
  void draw() override {
    double rr = r + std::sin(t * 0.2) * 0.8;
    pxCircle(x, y, rr, PAL(flash ? '7' : '3'));
    pxCircle(x, y, rr - 1, PAL(flash ? '7' : 'b'));
    pxCircle(x + std::sin(t * 0.05) * 2, y, std::max(1.0, rr / 3), PAL('3'));
    fillRect(jr(x - rr / 2), jr(y - rr / 2), 2, 1, PAL('7'));
  }
};

// ---------- BOO: chases and haunts you... unless you move forward, then it's too shy ----------
struct Boo : Enemy {
  int cd = 60;
  explicit Boo(double x_) : Enemy(x_, -14) { hp = 44; r = 8; score = 700; gems = 5; tip = "boo"; }
  bool shy() const { return G->p.advT > 0 && !G->p.dead; }
  int onShot(Shot &s) override { return shy() ? Enemy::onShot(s) : R_PASS; }
  void update() override {
    Player &p = G->p;
    if (t > 760) { y -= 1.2; return; }
    if (shy()) { vx *= 0.85; vy *= 0.85; }
    else {
      double tx = p.x, ty = std::min(p.y - 70, 210.0), a = angTo(x, y, tx, ty);
      double sp = d2(x, y, tx, ty) > 16 ? 0.75 : 0;
      vx += (std::cos(a) * sp - vx) * 0.05;
      vy += (std::sin(a) * sp - vy) * 0.05;
      if (--cd <= 0) {
        cd = 70;
        BOpt o; o.wave = 0.6;
        if (canFire(*this)) for (int i = -1; i <= 1; i++) shoot(x, y, aim(*this) + i * 0.35, 1.1, 'm', 'd', o);
      }
    }
    x += vx; y += vy;
  }
  void draw() override {
    const bool solid = shy();
    drawSpr(solid ? SPR.booShy : SPR.boo, x, y + std::sin(t * 0.08) * 1.5, flash > 0,
            solid ? 1 : 0.48 + std::sin(t * 0.1) * 0.15);
  }
};

// ---------- RAMMER: telegraphs, then charges straight through — wrecking anything in its way ----------
struct Rammer : Enemy {
  double ty, ang = PI / 2; int mode = 0, mt = 0;
  Rammer(double x_, double ty_ = rnd(30, 70)) : Enemy(x_, -14), ty(ty_) {
    hp = G->stage < 2 ? 31 : 16; r = 7; score = 300; gems = 2; spr = &SPR.rammer; tip = "rammer";
  }
  bool armoured() const { return mode < 2 || mt < 24; }  // Carry the charge through the front line first.
  int onShot(Shot &s) override { return armoured() ? R_BLOCK : Enemy::onShot(s); }
  void update() override {
    mt++;
    if (mode == 0) { y += (ty - y) * 0.08; if (mt > 40) { mode = 1; mt = 0; } }
    else if (mode == 1) {
      if (mt < 45 && !G->p.dead) ang = aim(*this);
      if (mt > 66) { mode = 2; mt = 0; sfx("blink"); }
    } else {
      double sp = std::min(7.0, mt * 0.5);
      x += std::cos(ang) * sp; y += std::sin(ang) * sp;
      if (mt % 2) spark(x, y, '9', 1, 0.6);
      forEnemies([&](EP &e) {
        if (e.get() == this || e->dead || e->isBoss || !e->hittable || e->rammed) return;
        double rr = e->r + r;
        if (d2(e->x, e->y, x, y) < rr * rr) {
          e->rammed = true;
          e->damage(80);
          if (e->dead) { addScore(500); popText(e->x, e->y - 12, "FRIENDLY FIRE!", 'b', 60); }
        }
      });
    }
  }
  void draw() override {
    if (mode == 1) {
      double ca = std::cos(ang), sa = std::sin(ang);
      Col c = PAL(mt % 6 < 3 ? '8' : '2');
      for (int d = 12; d < 380; d += 8) fillRect(jr(x + ca * d) - 1, jr(y + sa * d) - 1, 2, 2, c);
    }
    int shake = mode == 1 && mt > 45 ? (mt % 2) * 2 - 1 : 0;
    drawSpr(*spr, x + shake, y, flash > 0);
    if (armoured()) pxRing(x + shake, y, r + 3, PAL('c'), 4);
  }
};

// ---------- TAFFY JACK: drag one end of a sweeping candy rope ----------
struct TaffyJack : Enemy {
  static constexpr int enter = 38, launch = 72;
  static constexpr double ropeHalf = 2.5;
  int anchor;
  explicit TaffyJack(bool fromLeft) : Enemy(fromLeft ? 120 : 60, -14), anchor(fromLeft ? 0 : W - 1) {
    hp = 54; r = 8; score = 480; gems = 4; spr = &SPR.taffy; tip = "taffy"; boomCols = {'e', '8', '7'};
  }
  int openSide() const { return anchor == 0 ? 1 : -1; }
  int onShot(Shot &s) override {
    return (s.x - s.vx - x) * openSide() >= 3 ? Enemy::onShot(s) : R_BLOCK;
  }
  void update() override {
    if (t <= enter) y = lerp(-14, 57, t / double(enter));
    if (t == enter) sfx("tink");
    if (t < launch) return;
    if (t == launch) sfx("blink");
    y += 2.35 * DIFF();
    const Player &p = G->p;
    if (std::fabs(p.y - y) < ropeHalf && p.x >= std::min<double>(anchor, x) && p.x <= std::max<double>(anchor, x))
      playerHit();
  }
  void draw() override {
    if (t >= enter) {
      int x0 = std::min(anchor, jr(x)), x1 = std::max(anchor, jr(x)), row = jr(y);
      if (t < launch) {
        Col col = withA(PAL('e'), lerp(0.4, 0.85, (t - enter) / double(launch - enter)));
        for (int i = x0; i <= x1; i += 8) fillRect(i, row, std::min(4, x1 - i + 1), 1, col);
      } else {
        fillRect(x0, row - 2, x1 - x0 + 1, 5, PAL(G->freeze ? '1' : '2'));
        fillRect(x0, row, x1 - x0 + 1, 1, PAL(G->freeze ? 'c' : 'e'));
      }
    }
    Enemy::draw();
    fillRect(jr(x) + 9 * openSide() - 1, jr(y) - 2, 2, 4, PAL('a'));
  }
};

// ---------- TOGGLE TWINS: damage transfers the opening to the other twin ----------
struct ToggleTwin : Enemy {
  struct Link { int lit; double charge = 0; bool broken = false; };
  static constexpr double flipAt = 9;
  shared_ptr<Link> link;
  double depth;
  int side;
  ToggleTwin(double x_, double depth_, int side_, const shared_ptr<Link> &link_)
      : Enemy(x_, -14), link(link_), depth(depth_), side(side_) {
    hp = 31; r = 7; score = 340; gems = 3; spr = &SPR.twin; tip = "twins"; boomCols = {'3', 'b', '7'};
    noTarget = !lit();
  }
  static void spawnPair(double center, double depth, int first) {
    auto link = make_shared<Link>(Link{first});
    spawn(make_shared<ToggleTwin>(center - 38, depth, 0, link));
    spawn(make_shared<ToggleTwin>(center + 38, depth, 1, link));
  }
  bool lit() const { return link->broken || link->lit == side; }
  void update() override {
    hover(depth, 470);
    noTarget = !lit();
    if (t >= 78 && t < 470 && (t - 78) % 76 == 0 && lit() && canFire(*this)) {
      fanShot(x, y + 5, aim(*this), 3, 0.23, 2.25, 'm', 'b');
      sfx("tick", 1);
    }
  }
  int onShot(Shot &s) override { return lit() ? Enemy::onShot(s) : R_BLOCK; }
  void damage(double d) override {
    if (!lit()) return;
    const double applied = link->broken ? d : std::min(d, flipAt - link->charge);
    Enemy::damage(applied);
    if (!dead && !link->broken && (link->charge += applied) >= flipAt) {
      link->charge = 0;
      link->lit = 1 - side;
      noTarget = true;
      sfx("select");
    }
  }
  void onDeath() override { link->broken = true; }
  void draw() override {
    bool open = lit();
    drawSpr(*spr, x, y, open && flash > 0, open ? 1 : 0.58);
    int ix = jr(x), iy = jr(y);
    if (open) {
      fillRect(ix - 1, iy - 10, 3, 2, PAL('a'));
      fillRect(ix, iy - 8, 1, 1, PAL('a'));
    } else {
      fillRect(ix - 3, iy - 1, 7, 3, PAL('1'));
      fillRect(ix - 3, iy, 7, 1, PAL('6'));
    }
  }
};

// Once sounded, an echo riff is a hazard on its own, even if the Bell is shot down.
struct EchoRiff : Enemy {
  static constexpr int spacing = 18, delay = 48, pulse = 10, count = 3;
  static constexpr double radius = 14;
  struct Mark { double x = 0, y = 0; int ringsAt = 0; };
  std::array<Mark, count> marks{};
  EchoRiff() : Enemy(0, -14) { hittable = contact = cull = false; }
  void update() override {
    const Player &p = G->p;
    int beat = t - 1, slot = beat / spacing;
    if (!p.dead && slot < count && beat % spacing == 0) {
      marks[slot] = {p.x, p.y, t + delay};
      sfx("note", 69 + 3 * slot);
    }
    if (t >= 1 + (count - 1) * spacing + delay + pulse) { dead = true; return; }
    for (const Mark &m : marks) {
      if (m.ringsAt == 0) continue;
      int age = t - m.ringsAt;
      if (age == 0) sfx("pop");
      if (age >= 0 && age < pulse && d2(p.x, p.y, m.x, m.y) < radius * radius) playerHit();
    }
  }
  void draw() override {
    bool frozen = G->freeze > 0;
    for (const Mark &m : marks) {
      if (m.ringsAt == 0) continue;
      int age = t - m.ringsAt;
      if (age < 0) {
        Col col = withA(PAL(frozen ? 'c' : '9'), 0.68);
        pxRing(m.x, m.y, radius, col, 4);
        pxRing(m.x, m.y, lerp(3, radius, -age / double(delay)), col, 4);
      } else if (age < pulse) {
        Col col = PAL(frozen ? 'c' : '9');
        pxCircle(m.x, m.y, radius, withA(col, 0.3));
        pxRing(m.x, m.y, radius, col, 2.2);
      }
    }
  }
};

// ---------- ECHO BELL: mark the last few player positions, then ring them in order ----------
struct EchoBell : Enemy {
  static constexpr int repeat = 150;
  double homeX, depth;
  EchoBell(double x_, double depth_) : Enemy(x_, -14), homeX(x_), depth(depth_) {
    hp = 48; r = 8; score = 520; gems = 5; spr = &SPR.echo; tip = "echo"; boomCols = {'9', 'a', '4'};
  }
  void update() override {
    hover(depth, 460);
    x = homeX + std::sin(t * 0.032) * 10;
    if (t <= 3 * repeat && (t - 1) % repeat == 0) spawn(make_shared<EchoRiff>());
  }
};
