// Run state, pilots, shots, bullets, items, effects.
#pragma once
#include "sprites.hpp"
#include "sfx.hpp"
#include "soundtracks.hpp"

struct Enemy;
struct Boss;
using EP = shared_ptr<Enemy>;
enum ShotRes { R_HIT, R_BLOCK, R_REFLECT, R_PASS };

struct Shot {
  double x, y, vx, vy, r = 3, dmg;
  const Spr *spr;
  bool dead = false, homing = false, pierce = false;
  int id = 0;
  EP tg;
  vector<uint32_t> hits;
};
struct Bullet {
  double x, y, vx, vy, r = 2;
  char sz = 's', col = 'e';
  const Spr *spr = nullptr;
  int t = 0, bounce = 0, homeT = 0, beatOffset = -1;
  bool grazed = false, dead = false, warn = false, reaimed = false;
  double ax = 0, ay = 0, wave = 0;
  EP orbit;
  double oa = 0, orr = 0, otr = 0;
};
struct BOpt { const Spr *spr = nullptr; double r = -1, wave = 0; int homeT = 0, bounce = 0, beatOffset = -1; };
enum ItemType { IT_GEM, IT_COIN, IT_POWER };
struct Item { int type; double x, y, vx, vy; int t = 0, g = 0; bool magnet = false, dead = false; };
struct Particle { double x, y, vx, vy; int life; char c; int s; bool dead = false; };
struct Ring { double x, y, r, vr; int life; char c; bool dead = false; };
struct FText { double x, y; string s; char col; int life; bool dead = false; };

struct CharDef { const char *id, *name; char col; const Spr *spr; const char *sp; const char *desc[3]; };
const CharDef CHARS[3] = {
    {"nova", "NOVA", '8', &SPR.nova, "REFLECT", {"SPREAD SHOT", "SPECIAL: MIRROR SHIELD", "BOUNCE BULLETS BACK!"}},
    {"luma", "LUMA", 'c', &SPR.luma, "STOPWATCH", {"HOMING STARS", "SPECIAL: STOPWATCH", "FROZEN SHOTS = GEMS!"}},
    {"zap", "ZAP", 'a', &SPR.zap, "BLINK", {"PIERCING LASER", "SPECIAL: BLINK DASH", "3 CHARGES, ZAP THRU!"}},
};
inline bool isChar(const CharDef *c, const char *id) { return std::strcmp(c->id, id) == 0; }

// First-encounter tips: every gimmick is explained the moment it shows up.
const std::map<string, string> TIPS = {
    {"zippy", "ZIPPY: CLEAR A CHAIN FOR POWER"},
    {"puffer", "PUFFER: SHOOT IT BEFORE IT BURSTS"},
    {"taffy", "TAFFY JACK: SHOOT FROM THE OPEN SIDE"},
    {"twins", "TOGGLE TWINS: SHOOT THE LIT TWIN"},
    {"echo", "ECHO BELL: ITS MARKS OUTLAST IT"},
    {"dicey", "DICEY: HIT A LANDED 6 FOR 6X POINTS"},
    {"pinata", "PINATA: HITS DROP COINS"},
    {"minelayer", "MINES: SHOOT TO CHAIN EXPLOSIONS"},
    {"copycat", "COPYCAT: BAIT THE SHOT, THEN PUNISH"},
    {"boo", "BOO: ADVANCE TO MAKE IT VULNERABLE"},
    {"shell", "SPINSHELL: SHOOT THROUGH THE GAP"},
    {"splitter", "SPLITTER: SPLITS IN TWO, TWICE"},
    {"rammer", "RAMMER: DODGE AND BAIT ITS CHARGE"},
    {"magnet", "MAGNETRON: SHOOT AFTER THE CORE OPENS"},
};
const long long EXTENDS[4] = {60000, 160000, 320000, 520000};
constexpr int CONTINUE_LIMIT = 3;
// Lives in reserve at the start of a run and after a continue (a setting, independent of difficulty).
constexpr int MIN_LIVES = 1, MAX_LIVES = 5, DEFAULT_LIVES = 3;

// EASY is the original tuning; every multiplier at 1 (and no extras) keeps its patterns (and replays) exact.
// Each step up also adds reinforcement waves to the stage timelines (stages.hpp).
struct DifficultyDef {
  const char *name;
  char col;
  double bulletSpeed;  // enemy bullet speed
  double density;      // bullets per ring/fan volley
  double aggression;   // enemy fire rate and charge speed
  double toughness;    // enemy health (bosses get half the increase)
  int chainExtra;      // extra ships in every popcorn chain
};
const DifficultyDef DIFFICULTIES[] = {
    {"EASY", 'b', 1.0, 1.0, 1.0, 1.0, 0},
    {"NORMAL", 'a', 1.1, 1.2, 1.15, 1.25, 1},
    {"HARD", '9', 1.2, 1.4, 1.3, 1.5, 2},
    {"PANIC", '8', 1.3, 1.6, 1.45, 1.8, 3},
};
constexpr int DIFFICULTY_COUNT = std::size(DIFFICULTIES);

struct DebugOpts {
  bool god = false, autoplay = false, boss = false;
  int stage = 0, speed = 1, ch = -1;
  long sim = 0;            // >0: headless simulation for N frames, prints a log
  string shot;             // screenshot path
  long shotAt = 0;         // frames before screenshot
} DBG;

struct Chain { int n = 0, killed = 0; bool broken = false; };
struct ScriptEntry { int t; bool warn; std::function<void()> fn; };
struct FlightInput {
  double x = 0, y = 0;
  bool focus = false, special = false;
  bool operator==(const FlightInput &o) const { return x == o.x && y == o.y && focus == o.focus && special == o.special; }
};
struct Player {
  static constexpr double hitRadius = 1.4;  // Player portion of the bullet overlap radius.
  double x = W / 2.0, y = H - 36, meter = 50, moveX = 0, moveY = 0, pullX = 0, pullY = 0;
  int inv = 120, dead = 0, fireT = 0, fireN = 0, advT = 0, t = 0;
  bool focus = false;
};
struct Game {
  int ci = 0;
  const CharDef *ch = nullptr;
  long long score = 0, bossBonus = 0;
  int diff = 0, reserves = DEFAULT_LIVES, lives = 0, power = 1, extend = 0, continues = 0;
  struct { long long score; int power, extend; double meter; } checkpoint{};
  bool invulnerable = false, bossRush = false;
  std::set<string> seen;
  Player p;
  int stage = 0, t = 0, st = 0;
  size_t si = 0;
  vector<ScriptEntry> script;
  vector<EP> enemies;
  vector<Bullet> eb;
  vector<Shot> ps;
  vector<Item> items;
  vector<Particle> parts;
  vector<FText> texts;
  vector<Ring> rings;
  shared_ptr<Boss> boss;
  int freeze = 0, shield = 0, chainId = 0, mineCombo = 0, mineComboT = 0, graze = 0, clearT = 0, overT = 0;
  int beatK = 99, warnT = 0;
  double shake = 0;
  bool collectAll = false;
  std::map<int, Chain> chains;
  struct { string text; int t = 0; } tip;
  struct { double x0 = 0, y0 = 0, x1 = 0, y1 = 0; int t = 0; } blinkFx;
};
std::unique_ptr<Game> G;
const DifficultyDef &difficulty() { return DIFFICULTIES[G->diff]; }

const StageScore &stageScore() { return soundtrack().stages[G->stage]; }

// ---------- Enemy base (bodies in enemies.hpp) ----------
uint32_t nextUid = 1;
struct Enemy : std::enable_shared_from_this<Enemy> {
  uint32_t uid = nextUid++;
  double x, y, vx = 0, vy = 0, hp = 10, r = 6;
  int t = 0, flash = 0, gems = 3;
  long long score = 100;
  bool dead = false, killed = false, entered = false, contact = true, hittable = true, cull = true;
  bool noTarget = false, escaped = false, rammed = false, isBoss = false;
  const Spr *spr = nullptr;
  string tip;
  vector<char> boomCols;
  Enemy(double x_, double y_) : x(x_), y(y_) {}
  virtual ~Enemy() = default;
  virtual void step();
  virtual void update();
  virtual int onShot(Shot &s);
  virtual void damage(double d);
  virtual void kill();
  virtual void onDeath() {}
  virtual void draw();
  virtual bool isMine() const { return false; }
  void hover(double ty, int stay, double k = 0.04);
};
// Iterate enemies safely while callbacks may spawn more.
template <class F> void forEnemies(F f) {
  size_t n = G->enemies.size();
  for (size_t i = 0; i < n; i++) { EP e = G->enemies[i]; f(e); }
}

vector<ScriptEntry> stageScript(int n);
const char *stageName(int n);
constexpr int STAGE_COUNT = 3;
void startStage(int n);

void newRun(int ci, uint32_t seed, int diff, int reserves, bool practice = false) {
  rngEngine().seed(seed);
  nextUid = 1;
  G = std::make_unique<Game>();
  G->ci = ci; G->ch = &CHARS[ci];
  G->diff = diff; G->reserves = G->lives = reserves;
  G->invulnerable = practice && DBG.god;
  G->bossRush = practice && DBG.boss;
  startStage(practice ? DBG.stage : 0);
}
void startStage(int n) {
  double meter = G->p.meter;
  Game &g = *G;
  g.stage = n; g.t = 0; g.st = 0; g.si = 0;
  g.enemies.clear(); g.eb.clear(); g.ps.clear(); g.items.clear(); g.parts.clear(); g.texts.clear(); g.rings.clear();
  g.boss.reset(); g.freeze = g.shield = 0; g.shake = 0; g.tip.t = 0;
  g.chains.clear(); g.chainId = 0; g.mineCombo = g.mineComboT = 0; g.graze = 0; g.clearT = g.overT = 0;
  g.beatK = 99; g.warnT = 0; g.collectAll = false; g.blinkFx.t = 0;
  g.checkpoint = {g.score, g.power, g.extend, meter};
  g.bossBonus = 0;
  g.p = Player(); g.p.meter = meter;
  g.script = stageScript(n);
  if (g.bossRush)
    for (size_t i = 0; i < g.script.size(); i++)
      if (g.script[i].warn) { g.si = i; g.st = g.script[i].t; break; }
  BG.reset();
  const StageScore &music = stageScore();
  Audio.play(g.bossRush ? music.warning : music.flight[0], Quantize::Beat, true);
}
bool continueStage() {
  if (G->continues >= CONTINUE_LIMIT) return false;
  G->continues++;
  G->score = G->checkpoint.score;
  G->power = G->checkpoint.power;
  G->extend = G->checkpoint.extend;
  G->p.meter = G->checkpoint.meter;
  G->lives = G->reserves;
  startStage(G->stage);
  return true;
}

// ---------- Helpers ----------
void popText(double x, double y, const string &s, char col = '7', int life = 50) { G->texts.push_back({x, y, s, col, life}); }
void addScore(double v) {
  G->score += (long long)std::llround(v);
  while (G->extend < 4 && G->score >= EXTENDS[G->extend]) {
    G->extend++; G->lives++;
    popText(G->p.x, G->p.y - 16, "1UP!", 'b', 90);
    sfx("extend");
  }
}
void spark(double x, double y, char col, int n = 3, double spd = 1.5) {
  for (int i = 0; i < n; i++) {
    double a = rnd(TAU), v = rnd(0.3, spd);
    G->parts.push_back({x, y, std::cos(a) * v, std::sin(a) * v, rndi(8, 16), col, 1});
  }
}
void explode(double x, double y, int n = 14, vector<char> cols = {'a', '9', '8', '7'}, double spd = 2.4, bool ring = true) {
  if (cols.empty()) cols = {'a', '9', '8', '7'};
  for (int i = 0; i < n; i++) {
    double a = rnd(TAU), v = rnd(0.4, spd);
    G->parts.push_back({x, y, std::cos(a) * v, std::sin(a) * v, rndi(14, 30), cols[size_t(rnd() * cols.size())], rnd() < 0.3 ? 2 : 1});
  }
  if (ring) G->rings.push_back({x, y, 2, 1.6 + spd * 0.4, 14, cols[0]});
}
void showTip(const string &text) { G->tip.text = text; G->tip.t = 300; }
EP spawn(EP e) {
  // Bosses scale their own health pool; mines and invulnerable props (hp >= 1e6) keep theirs.
  if (!e->isBoss && !e->noTarget && e->hp < 1e6) e->hp *= difficulty().toughness;
  G->enemies.push_back(e);
  if (!e->tip.empty() && !G->seen.count(e->tip)) { G->seen.insert(e->tip); showTip(TIPS.at(e->tip)); }
  return e;
}
template <class T> shared_ptr<T> spawnT(shared_ptr<T> e) { spawn(e); return e; }
EP nearestEnemy(double x, double y, double maxD = 999) {
  EP best; double bd = maxD * maxD;
  for (auto &e : G->enemies) {
    if (e->dead || !e->hittable || e->noTarget || e->y < 0 || e->y > H) continue;
    double dd = d2(x, y, e->x, e->y);
    if (dd < bd) { bd = dd; best = e; }
  }
  return best;
}
bool canFire(const Enemy &e) {
  const Player &p = G->p;
  return e.y > 2 && e.y < H - 70 && e.x > 0 && e.x < W && !p.dead && G->clearT == 0 && e.y < p.y - 24;
}
double aim(const Enemy &e) { return angTo(e.x, e.y, G->p.x, G->p.y); }
double stageRamp() { return 1 + G->stage * 0.18; }
double DIFF() { return stageRamp() * difficulty().aggression; }
bool bossDying();

// ---------- Enemy bullets ----------
void shoot(double x, double y, double a, double spd, char sz = 's', char col = 'e', BOpt o = {}) {
  if (G->clearT > 0 || bossDying()) return;
  spd *= std::min(1.35, stageRamp()) * difficulty().bulletSpeed;
  Bullet b;
  b.x = x; b.y = y; b.vx = std::cos(a) * spd; b.vy = std::sin(a) * spd;
  b.sz = sz; b.col = col; b.r = BR(sz) ? BR(sz) : 2; b.spr = bulletSpr(sz, col);
  b.wave = o.wave; b.homeT = o.homeT; b.bounce = o.bounce; b.beatOffset = o.beatOffset;
  if (o.spr) b.spr = o.spr;
  if (o.r >= 0) b.r = o.r;
  G->eb.push_back(b);
}
void ringShot(double x, double y, int n, double spd, double off = 0, char sz = 's', char col = 'e', BOpt o = {}) {
  n = std::max(1, jr(n * difficulty().density));
  for (int i = 0; i < n; i++) shoot(x, y, off + double(i) / n * TAU, spd, sz, col, o);
}
// Denser fans keep their arc and parity, so an aimed centre bullet stays aimed.
void fanShot(double x, double y, double a, int n, double spread, double spd, char sz = 's', char col = 'e', BOpt o = {}) {
  if (n > 1) {
    int m = n + 2 * jr(n * (difficulty().density - 1) / 2 + 1e-9);  // epsilon: 5 * (1.2 - 1) / 2 rounds up
    if (m != n) { spread *= (n - 1.0) / (m - 1); n = m; }
  }
  for (int i = 0; i < n; i++) shoot(x, y, a + (n > 1 ? (i - (n - 1) / 2.0) * spread : 0), spd, sz, col, o);
}
void bulletToGem(Bullet &b) {
  if (b.dead) return;
  b.dead = true;
  Item it{IT_GEM, b.x, b.y, 0, 0};
  it.t = 20; it.magnet = true; it.g = (int(b.x * 7 + b.y)) & 3;
  G->items.push_back(it);
}
void clearBullets(bool toGems) {
  for (auto &b : G->eb) { if (toGems) bulletToGem(b); else { b.dead = true; spark(b.x, b.y, '6', 1); } }
}

void playerHit();
void reflectBullet(Bullet &b);
void updateBullets() {
  Player &p = G->p;
  bool frozen = G->freeze > 0;
  const double shieldR = 26;
  for (auto &b : G->eb) {
    if (b.dead) continue;
    if (!frozen) {
      b.t++;
      if (b.orbit) {
        Enemy &m = *b.orbit;
        if (m.dead) {  // released: fly outward tangentially
          b.vx = std::cos(b.oa + 1.2) * 1.4; b.vy = std::sin(b.oa + 1.2) * 1.4;
          b.orbit.reset();
        } else {
          b.oa += 0.035; b.orr += (b.otr - b.orr) * 0.04;
          b.x = m.x + std::cos(b.oa) * b.orr; b.y = m.y + std::sin(b.oa) * b.orr;
        }
      } else {
        double k = 1;
        if (b.beatOffset >= 0) {
          int beatFrame = G->beatK - b.beatOffset;
          k = beatFrame >= 0 && beatFrame < 12 ? (1 - beatFrame / 12.0) * 2.6 : 0;
        }
        b.x += b.vx * k; b.y += b.vy * k;
        b.vx += b.ax; b.vy += b.ay;
        if (b.wave != 0) b.x += std::cos(b.t * 0.1) * b.wave;
        if (b.bounce > 0 && ((b.x < 3 && b.vx < 0) || (b.x > W - 3 && b.vx > 0))) { b.vx = -b.vx; b.bounce--; }
        if (b.homeT > 0 && b.t < b.homeT) {  // gentle homing (mirror clone)
          double sp = std::hypot(b.vx, b.vy), a = std::atan2(b.vy, b.vx);
          double na = a + clampd(angDiff(angTo(b.x, b.y, p.x, p.y), a), -0.02, 0.02);
          b.vx = std::cos(na) * sp; b.vy = std::sin(na) * sp;
        }
      }
      if (b.x < -24 || b.x > W + 24 || b.y < -40 || b.y > H + 24) { b.dead = true; continue; }
    }
    if (p.dead) continue;
    double dd = d2(b.x, b.y, p.x, p.y);
    if (G->shield > 0 && dd < shieldR * shieldR) { reflectBullet(b); continue; }
    if (frozen) { if (dd < (b.r + 6) * (b.r + 6)) { bulletToGem(b); sfx("gem"); } continue; }
    double hr = b.r * 0.6 + Player::hitRadius;
    if (dd < hr * hr) { playerHit(); continue; }
    double gr = b.r + 10;
    if (!b.grazed && dd < gr * gr) {
      b.grazed = true; G->graze++;
      p.meter = std::min(100.0, p.meter + 2.2);
      addScore(20);
      spark(lerp(b.x, p.x, 0.5), lerp(b.y, p.y, 0.5), '7', 2, 1);
      sfx("graze");
    }
  }
  compact(G->eb);
}

// ---------- Player ----------
void addShot(double x, double y, double a, double spd, double dmg, const Spr *spr, double r = 3) {
  Shot s;
  s.x = x; s.y = y; s.vx = std::cos(a) * spd; s.vy = std::sin(a) * spd; s.r = r; s.dmg = dmg; s.spr = spr;
  G->ps.push_back(s);
}
void playerFire(bool focus) {
  Player &p = G->p;
  int pw = G->power;
  const double up = -PI / 2;
  p.fireN++;
  if (isChar(G->ch, "nova")) {
    p.fireT = 6;
    const int ns[4] = {3, 5, 5, 7};
    const double sps[4] = {0.17, 0.15, 0.19, 0.17};
    int n = ns[pw - 1];
    double sp = focus ? 0.05 : sps[pw - 1];
    for (int i = 0; i < n; i++) addShot(p.x, p.y - 6, up + (i - (n - 1) / 2.0) * sp, 6.5, 1, &SPR.shotNova);
  } else if (isChar(G->ch, "luma")) {
    p.fireT = 5;
    addShot(p.x - 3, p.y - 6, up, 7, 1.3, &SPR.shotLuma);
    addShot(p.x + 3, p.y - 6, up, 7, 1.3, &SPR.shotLuma);
    if (p.fireN % 2 == 0)
      for (int i = 0; i < pw; i++) {
        int side = i % 2 ? 1 : -1;
        double a = up + side * (0.6 + (i >> 1) * 0.5);
        addShot(p.x + side * 6, p.y, a, 3.5, 1.25, &SPR.starLuma);
        G->ps.back().homing = true; G->ps.back().id = i;
      }
  } else {
    p.fireT = 4;
    int n = pw + 1;
    double gap = focus ? 2.5 : 5;
    for (int i = 0; i < n; i++) {
      double off = (i - (n - 1) / 2.0) * gap, a = up + (focus ? 0 : off * 0.012);
      addShot(p.x + off, p.y - 8, a, 9, 0.9, &SPR.shotZap, 2);
      G->ps.back().pierce = true;
    }
  }
  sfx("shot", G->ci);
}
void blink() {
  Player &p = G->p;
  double dx = p.moveX, dy = p.moveY, l = std::hypot(dx, dy);
  if (l < 0.2) { dx = 0; dy = -1; l = 1; }
  dx /= l; dy /= l;
  double x0 = p.x, y0 = p.y, x1 = clampd(x0 + dx * 76, 6, W - 6), y1 = clampd(y0 + dy * 76, 12, H - 8);
  for (auto &b : G->eb) if (segD2(b.x, b.y, x0, y0, x1, y1) < 16 * 16) bulletToGem(b);
  forEnemies([&](EP &e) {
    if (!e->dead && e->hittable && segD2(e->x, e->y, x0, y0, x1, y1) < (e->r + 10) * (e->r + 10)) e->damage(e->isBoss ? 30 : 45);
  });
  for (int i = 0; i <= 12; i++) spark(lerp(x0, x1, i / 12.0) + rnd(-3, 3), lerp(y0, y1, i / 12.0) + rnd(-3, 3), pick({'a', '7', 'c'}), 2, 1.2);
  p.x = x1; p.y = y1; p.inv = std::max(p.inv, 45);
  G->blinkFx = {x0, y0, x1, y1, 14};
  G->shake = std::max(G->shake, 4.0);
  sfx("blink");
}
void trySpecial() {
  Player &p = G->p;
  if (p.dead || G->clearT > 0) return;
  if (isChar(G->ch, "zap")) {
    if (p.meter < 33) { sfx("nope"); return; }
    p.meter -= 33;
    blink();
    return;
  }
  if (p.meter < 100) { sfx("nope"); return; }
  p.meter = 0;
  if (isChar(G->ch, "nova")) { G->shield = 130; sfx("shield"); }
  else { G->freeze = 180; sfx("freeze"); }
}
void reflectBullet(Bullet &b) {
  b.dead = true;
  EP tg = nearestEnemy(b.x, b.y);
  double a = tg ? angTo(b.x, b.y, tg->x, tg->y) : -PI / 2 + rnd(-0.4, 0.4);
  addShot(b.x, b.y, a, 5, 4, &SPR.refl);
  spark(b.x, b.y, 'e', 2);
  sfx("reflect");
}
void playerHit() {
  Player &p = G->p;
  if (G->invulnerable || p.inv > 0 || p.dead || G->shield > 0 || G->clearT > 0) return;
  explode(p.x, p.y, 40, {'8', '9', 'a', '7'}, 3.2);
  G->rings.push_back({p.x, p.y, 4, 4, 30, '7'});
  sfx("die");
  G->shake = 14;
  p.dead = 70;
  if (G->power > 1) { G->power--; G->items.push_back({IT_POWER, p.x, p.y - 10, 0, -2}); }
  clearBullets(false);
  p.meter = std::min(100.0, p.meter + 40);
  if (G->lives <= 0) { G->overT = 100; p.dead = 99999; } else G->lives--;
}

void updatePlayer(const FlightInput &input) {
  Player &p = G->p;
  p.t++;
  p.focus = input.focus;
  if (p.inv > 0) p.inv--;
  if (p.advT > 0) p.advT--;
  if (p.dead > 0) {
    if (--p.dead == 0) { p.x = W / 2.0; p.y = H - 30; p.inv = 150; sfx("respawn"); }
    return;
  }
  p.moveX = input.x; p.moveY = input.y;
  if (input.y < -0.4) p.advT = 12;
  p.x = clampd(p.x + input.x + p.pullX, 6, W - 6);
  p.y = clampd(p.y + input.y + p.pullY, 12, H - 8);
  p.pullX = p.pullY = 0;
  if (input.special) trySpecial();
  if (--p.fireT <= 0 && G->clearT == 0) playerFire(input.focus);
  p.meter = std::min(100.0, p.meter + 0.085);
}

// ---------- Items ----------
void dropGems(double x, double y, int n, int type = IT_GEM) {
  for (int i = 0; i < n; i++) {
    double a = rnd(TAU), v = rnd(0.5, 2.2);
    Item it{type, x, y, std::cos(a) * v, std::sin(a) * v - 1};
    it.g = rndi(0, 3);
    G->items.push_back(it);
  }
}
void dropPower(double x, double y) { G->items.push_back({IT_POWER, x, y, 0, -2}); }
void updateItems() {
  Player &p = G->p;
  for (auto &it : G->items) {
    it.t++;
    double dd = d2(it.x, it.y, p.x, p.y);
    bool pull = !p.dead && it.t > 14 && (it.magnet || G->collectAll || p.y < 110 || dd < 44 * 44);
    if (pull) {
      double a = angTo(it.x, it.y, p.x, p.y), sp = std::min(9.0, 3 + it.t * 0.06);
      it.x += std::cos(a) * sp; it.y += std::sin(a) * sp;
    } else {
      it.vx *= 0.94; it.vy = std::min(it.vy + 0.06, 1.1);
      it.x += it.vx; it.y += it.vy;
      if (it.type == IT_POWER) it.x = clampd(it.x, 6, W - 6);
    }
    if (it.y > H + 10) { it.dead = true; continue; }
    if (!p.dead && dd < 12 * 12) {
      it.dead = true;
      if (it.type == IT_GEM) { addScore(10 + G->graze / 15); sfx("gem"); }
      else if (it.type == IT_COIN) { addScore(150); sfx("coin"); }
      else {
        if (G->power < 4) { G->power++; popText(p.x, p.y - 14, G->power == 4 ? "MAX POWER!" : "POWER UP!", 'a', 60); }
        else addScore(2000);
        sfx("power");
      }
    }
  }
  compact(G->items);
}
void updateFx() {
  for (auto &q : G->parts) { q.x += q.vx; q.y += q.vy; q.vx *= 0.95; q.vy *= 0.95; if (--q.life <= 0) q.dead = true; }
  compact(G->parts);
  for (auto &r : G->rings) { r.r += r.vr; r.vr *= 0.92; if (--r.life <= 0) r.dead = true; }
  compact(G->rings);
  for (auto &t : G->texts) { t.y -= 0.4; if (--t.life <= 0) t.dead = true; }
  compact(G->texts);
  if (G->blinkFx.t > 0) G->blinkFx.t--;
}

// ---------- Autopilot (debug: --auto) ----------
bool autopilot(double &mx, double &my) {
  Player &p = G->p;
  EP tgt = nearestEnemy(p.x, p.y);
  double tx = tgt ? tgt->x : W / 2.0, bs = 1e18;
  mx = my = 0;
  for (int i = 0; i < 9; i++) {
    double dx = (i % 3 - 1) * 2.3, dy = (i / 3 - 1) * 2.3;
    double nx = clampd(p.x + dx * 5, 6, W - 6), ny = clampd(p.y + dy * 5, 12, H - 8), s = 0;
    for (auto &b : G->eb) {
      double dd = d2(nx, ny, b.x + b.vx * 5, b.y + b.vy * 5);
      if (dd < 1200) s += 1200 / (dd + 4);
    }
    for (auto &e : G->enemies)
      if (e->contact && !e->dead) { double rr = e->r + 16; if (d2(nx, ny, e->x, e->y) < rr * rr) s += 300; }
    s += std::fabs(nx - tx) * 0.15 + std::fabs(ny - (H - 60)) * 0.04;
    if (s < bs) { bs = s; mx = dx; my = dy; }
  }
  return p.meter >= 100 || (isChar(G->ch, "zap") && p.meter >= 33 && bs > 60);
}
