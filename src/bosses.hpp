// Bosses: four health segments, each with its own attack.
#pragma once
#include "enemies.hpp"

struct Phase { const char *name, *tip; int patternLength; };
struct Boss : Enemy {
  string name;
  double maxhp, homeY = 60;
  int phase = 0, ptime = 0, intro = 0, dying = 0;
  bool entering = true, shielded = false;
  const std::array<Phase, 4> phases;
  // Bosses take half the difficulty's toughness: their fights already run on fixed pattern timers.
  Boss(const char *n, double hp_, const Spr *s, std::array<Phase, 4> attacks)
      : Enemy(W / 2.0, -40), name(n), maxhp(hp_ * (1 + (difficulty().toughness - 1) / 2)), phases(attacks) {
    hp = maxhp; spr = s; isBoss = true; cull = false; score = 20000; gems = 0; r = 18;
  }
  virtual bool conductsScore() const { return false; }
  virtual void phaseStart(int) {}
  virtual void phaseUpdate(int) {}
  // Most attacks count active frames; Maestro counts completed attack beats.
  virtual int elapsedPatternUnits() const { return ptime; }
  const Phase &phaseInfo() const { return phases[size_t(phase)]; }
  int patternRemaining() const { return std::max(0, phaseInfo().patternLength - elapsedPatternUnits()); }
  double phaseHp(int i) const { return maxhp * (int(phases.size()) - i) / phases.size(); }
  bool segmentSpent() const { return hp <= phaseHp(phase + 1); }
  bool damageable() const { return !entering && !intro && !shielded && !dying && !dead && !segmentSpent(); }
  void update() override { phaseUpdate(phase); }
  void step() override {
    t++;
    if (dying > 0) {
      hittable = false; contact = false;
      if (dying % 12 == 0) {
        explode(x + rnd(-18, 18), y + rnd(-18, 18), 10, {'a', '9', '8', '7'}, 2.4);
        sfx("boom"); G->shake = std::max(G->shake, 6.0);
      }
      if (--dying == 0) finish();
      return;
    }
    if (entering) {
      y += (homeY - y) * 0.03;
      if (std::fabs(y - homeY) < 1) { entering = false; startPhase(0); }
      return;
    }
    if (intro > 0) { intro--; return; }
    if (segmentSpent() && patternRemaining() == 0) {
      if (phase + 1 == int(phases.size())) kill();
      else startPhase(phase + 1);
      return;
    }
    ptime++;
    update();
  }
  void startPhase(int i) {
    phase = i; ptime = 0; intro = 42; shielded = false;
    if (i > 0) {
      clearBullets(true);
      explode(x, y, 16, {'7', 'a', 'e', 'c'}, 2.5);
      sfx("phase", i);
    }
    if (!conductsScore() && i > 0) Audio.play(stageScore().boss[i], Quantize::Beat);
    showTip(phaseInfo().tip);
    phaseStart(i);
  }
  int onShot(Shot &s) override {
    return damageable() ? Enemy::onShot(s) : R_BLOCK;
  }
  void damage(double d) override {
    if (!damageable()) return;
    // Burst damage can empty this segment, never a later one.
    hp = std::max(phaseHp(phase + 1), hp - d);
    sfx("hit");
  }
  void kill() override {
    if (dying || dead) return;
    dying = 130;
    forEnemies([&](EP &e) {
      if (e.get() == this || e->dead) return;
      if (e->hittable && e->hp < 1e6) e->kill(); else e->dead = true;
    });
    clearBullets(true);
    G->collectAll = true;
    Audio.play(stageScore().clear, Quantize::Beat);
    sfx("bigboom");
  }
  void finish() {
    dead = true; killed = true;
    explode(x, y, 80, {'7', 'a', '9', '8', 'e', 'c'}, 5);
    for (int i = 0; i < 3; i++) G->rings.push_back({x, y, 4.0 + i * 6, 5.0 - i, 30, "7ae"[i]});
    dropGems(x, y, 40);
    addScore(score);
    long long bonus = 10000LL * (G->stage + 1) + G->lives * 5000LL;
    G->bossBonus = bonus;
    addScore(double(bonus));
    G->shake = 16;
    G->clearT = 320;
    sfx("bigboom");
  }
  void sway(double f, double a) { x = W / 2.0 + std::sin(ptime * f) * a; }
  void draw() override {
    double alpha = dying ? dying / 130.0 : intro ? 0.75 : 1;
    drawSpr(*spr, x, y, false, alpha);
  }
};
bool bossDying() { return G->boss && G->boss->dying; }

// =====================================================================
// STAGE 1 — GUMBALL GRANDE: volley its gumballs back into it.
// =====================================================================
struct Gumball : Enemy {
  bool big, owned = false;
  std::weak_ptr<Boss> boss;
  char col = pick({'8', 'a', 'b', 'c', 'e', '9'});
  Gumball(double x_, double y_, double vx_, bool big_, std::weak_ptr<Boss> b) : Enemy(x_, y_), big(big_), boss(std::move(b)) {
    vx = vx_; vy = 1.1; r = big ? 8 : 6; hp = 1e9; noTarget = true; score = 0;
  }
  void update() override {
    auto b = boss.lock();
    if (owned) {
      vy = std::max(vy - 0.03, -5.0);
      if (b) vx += clampd(b->x - x, -1, 1) * 0.03;
    } else vy = std::min(vy + 0.012, 2.0);
    x += vx; y += vy;
    if ((x < r && vx < 0) || (x > W - r && vx > 0)) { vx = -vx; sfx("tink"); }
    if (owned && b && !b->dead && !b->dying && d2(x, y, b->x, b->y) < (r + b->r) * (r + b->r)) {
      dead = true;
      b->damage(big ? 80 : 60);
      explode(x, y, 30, {col, '7', 'a'}, 3.5);
      popText(x, y + 10, "BONK!", 'a', 60);
      addScore(1000);
      sfx("bonk"); G->shake = 10;
    }
    if (big && !owned && y > H * 0.7) {
      dead = true;
      explode(x, y, 16, {col, '7'}, 2);
      ringShot(x, y, 10, 1.2, rnd(TAU), 's', col);
      sfx("pop");
    }
  }
  int onShot(Shot &s) override {
    vy -= 0.75; vx += (x - s.x) * 0.04; flash = 2;
    if (!owned && vy < 0) {
      owned = true; contact = false;
      popText(x, y, "VOLLEY!", 'b', 30);
      sfx("bonk");
    }
    return R_HIT;
  }
  void damage(double) override {}
  void draw() override {
    pxCircle(x, y, r, PAL(flash ? '7' : col));
    fillRect(jr(x - r / 2), jr(y - r / 2), 2, 2, PAL('7'));
    if (owned) pxRing(x, y, r + 2 + (t % 4 < 2 ? 1 : 0), PAL('b'), 3);
    else if (big && y > H * 0.5 && t % 6 < 3) pxRing(x, y, r + 2, PAL('8'), 3);
  }
};
struct GumballBoss : Boss {
  static constexpr int volleyCycle = 85, spiralCycle = 130, jawbreakerCycle = 100;
  static constexpr int railCycle = 112, railFire = 42;
  GumballBoss() : Boss("GUMBALL GRANDE", 1300, &SPR.gumball,
      {{{"GUMBALL VOLLEY", "SHOOT GUMBALLS BACK AT THE BOSS", 4 * volleyCycle},
        {"SUGAR RUSH SPIRAL", "WEAVE BETWEEN THE SPIRAL ARMS", 3 * spiralCycle},
        {"JAWBREAKER JAM", "SEND BIG GUMBALLS BACK BEFORE THEY BURST", 3 * jawbreakerCycle + 30},
        {"PINBALL PANIC", "WATCH THE WALLS FOR RICOCHETS", 4 * railCycle}}}) {
    r = 20; homeY = 58;
  }
  void phaseStart(int ph) override {
    if (ph > 0)
      forEnemies([](EP &e) { if (dynamic_cast<Gumball *>(e.get())) e->dead = true; });
  }
  double railY(bool right) const { return ((ptime / railCycle) % 2 == int(right)) ? 96 : 136; }
  void launch(double lvx = rnd(-1.4, 1.4), bool big = false) {
    spawn(make_shared<Gumball>(x, y + 24, lvx, big, std::static_pointer_cast<Boss>(shared_from_this())));
    sfx("pop");
  }
  void phaseUpdate(int ph) override {
    if (ph == 0) {
      sway(0.012, 45);
      if (ptime % volleyCycle == 20) launch();
      if (hp < maxhp * 0.82 && ptime % volleyCycle == 62) launch();
      if (ptime % 55 == 0 && canFire(*this)) fanShot(x, y + 20, aim(*this), 5, 0.2, 1.7, 's', 'e');
    } else if (ph == 1) {
      sway(0.008, 25);
      if (ptime % 4 == 0 && ptime > 30) {
        double a = ptime * 0.11;
        char c = "eabc"[(ptime / 4) % 4];
        shoot(x, y + 8, a, 1.5, 's', c);
        shoot(x, y + 8, a + PI, 1.5, 's', c);
      }
      if (ptime % spiralCycle == 65) launch();
    } else if (ph == 2) {
      sway(0.02, 55);
      if (ptime % jawbreakerCycle == 30) for (int k : {-1, 0, 1}) launch(k * 1.1, true);
      if (ptime % 36 == 0 && canFire(*this)) ringShot(x, y, 14, 1.3, ptime * 0.05, 's', '9');
    } else {
      sway(0.016, 46);
      int frame = ptime % railCycle;
      if (frame == railFire && canFire(*this)) {
        BOpt o; o.bounce = 2;
        fanShot(4, railY(false), 0.76, 3, 0.27, 2.7, 'm', 'e', o);
        fanShot(W - 4, railY(true), PI - 0.76, 3, 0.27, 2.7, 'm', '9', o);
        sfx("tink");
      }
      if (frame == 82) launch(0, true);
    }
  }
  void draw() override {
    Boss::draw();
    if (dying) return;
    int frame = ptime % railCycle;
    if (phase == 3 && !intro && frame > 0 && frame < railFire) {
      for (bool right : {false, true}) {
        int bx = right ? W - 4 : 0, by = jr(railY(right));
        int height = 8 + jr(12.0 * frame / railFire);
        fillRect(bx, by - height / 2, 4, height, PAL('2'));
        fillRect(bx + (right ? 0 : 3), by - height / 2, 1, height, PAL(right ? '9' : 'e'));
      }
    }
    double a = phase == 1 ? t * 0.3 : t * 0.03;
    fillRect(jr(x + 24), jr(y + 10), 3, 3, PAL('6'));
    fillRect(jr(x + 25 + std::cos(a) * 5), jr(y + 11 + std::sin(a) * 5), 2, 2, PAL('6'));
  }
};

// =====================================================================
// STAGE 2 — MAESTRO: every bullet moves on the beat.
// =====================================================================
struct Maestro : Boss {
  int beatLen = 30, beatT = 0, beatN = 0;
  Maestro() : Boss("MAESTRO", 1600, &SPR.maestro,
      {{{"OVERTURE", "THE NOTES MOVE ON THE BEAT", 12},
        {"PIANO ROLL", "FIND THE GAP IN EACH ROW OF KEYS", 12},
        {"SYNCOPATION", "PINK NOTES MOVE BETWEEN BEATS", 16},
        {"CRESCENDO", "WHITE NOTES AIM AT YOU ON THE NEXT BEAT", 20}}}) { homeY = 56; }
  bool conductsScore() const override { return true; }
  int elapsedPatternUnits() const override {
    // A volley needs its beat to travel before the phase can clear its bullets.
    return beatN > 0 && beatT < beatLen - 1 ? beatN - 1 : beatN;
  }
  void phaseStart(int ph) override {
    beatLen = ph == 0 ? 30 : ph == 3 ? 26 : 28;
    beatT = beatN = 0;
    G->beatK = 99;
  }
  void onBeat(int n) {
    BOpt beat; beat.beatOffset = 0;
    if (phase == 0) {
      BOpt o = beat; o.spr = &SPR.notes[n % 4]; o.r = 2.5;
      ringShot(x, y + 10, 12, 1.6, (n % 2) * (PI / 12), 's', 'e', o);
      if (n % 4 == 3) fanShot(x, y + 10, aim(*this), 5, 0.18, 2, 'm', 'a', beat);
    } else if (phase == 1) {
      if (n % 2 == 0) {
        double gc = W / 2.0 + std::sin(n * 0.55) * 55;
        for (int kx = 6; kx < W; kx += 11) {
          if (std::fabs(kx - gc) < 18) continue;
          shoot(kx, y + 18, PI / 2, 3, 'm', (kx / 11) % 2 ? '7' : 'd', beat);
        }
      } else fanShot(x, y + 10, aim(*this), 3, 0.3, 2.2, 'm', 'e', beat);
    } else if (phase == 2) {
      beat.spr = &SPR.notes[2]; beat.r = 2.5;
      BOpt off = beat; off.spr = &SPR.notes[1]; off.beatOffset = beatLen / 2;
      double row = y + 28 + 14 * (n % 2);
      fanShot(14, row, 1.05, 4, 0.23, 2.2, 'm', 'c', beat);
      fanShot(W - 14, row, PI - 1.05, 4, 0.23, 2.2, 'm', 'e', off);
    } else {
      if (beatLen > 18) beatLen--;
      ringShot(x, y + 10, 8, 1.3, n * 0.3, 's', 'c', beat);
      if (n % 4 == 2)
        for (auto &b : G->eb) if (!b.dead && b.beatOffset == 0 && !b.reaimed) { b.warn = true; b.spr = bulletSpr(b.sz, '7'); }
      if (n % 4 == 3)
        for (auto &b : G->eb) {
          if (b.dead || !b.warn) continue;
          double sp = std::hypot(b.vx, b.vy), a = angTo(b.x, b.y, G->p.x, G->p.y);
          b.vx = std::cos(a) * sp; b.vy = std::sin(a) * sp; b.warn = false; b.reaimed = true; b.spr = bulletSpr(b.sz, '8');
        }
    }
  }
  void update() override {
    sway(0.01, 40);
    G->beatK++;
    if (++beatT >= beatLen) {
      beatT = 0; beatN++;
      G->beatK = 0;
      sfx("tick", (beatN - 1) % 4 == 0);
      if (canFire(*this)) onBeat(beatN);
      // The bullets conduct the score. onBeat can shorten the upcoming beat in Crescendo.
      Audio.pulse(stageScore().boss[phase], beatN - 1, beatLen / 60.0);
    }
  }
  void draw() override {
    Boss::draw();
    if (dying) return;
    double k = double(beatT) / beatLen, a = -PI / 4 + std::sin(k * PI) * (PI / 2);
    for (int i = 0; i < 10; i++) fillRect(jr(x + 18 + std::cos(a) * i), jr(y + 18 - std::sin(a) * i), 1, 1, PAL('7'));
  }
};

// =====================================================================
// STAGE 3 — QUEEN MIRRA: mirrors, your evil clone, and a hall of fakes.
// =====================================================================
struct Mirra;
struct Shard : Enemy {
  std::weak_ptr<Boss> boss; double a; int cd = 0;
  Shard(shared_ptr<Boss> b, double a_) : Enemy(b->x, b->y), boss(b), a(a_) { r = 6; hp = 1e9; noTarget = true; cull = false; spr = &SPR.shard; score = 0; }
  void update() override {
    a += 0.022;
    if (auto b = boss.lock()) { x = b->x + std::cos(a) * 34; y = b->y + std::sin(a) * 34; }
    if (cd > 0) cd--;
  }
  int onShot(Shot &s) override {
    flash = 2;
    if (cd > 0) return R_PASS;
    cd = 7;
    shoot(s.x, s.y, angTo(s.x, s.y, G->p.x, G->p.y) + rnd(-0.25, 0.25), 2.1, 's', 'e');
    sfx("reflect");
    return R_REFLECT;
  }
  void damage(double) override {}
};
struct Clone : Enemy {
  std::weak_ptr<Mirra> boss; int fireT = 60, n = 0;
  explicit Clone(shared_ptr<Mirra> b);
  void update() override {
    x += clampd(W - G->p.x - x, -2.2, 2.2);
    y += (112 + std::sin(t * 0.04) * 8 - y) * 0.05;
    if (--fireT <= 0 && canFire(*this)) fire();
  }
  void fire() {
    n++;
    if (isChar(G->ch, "nova")) { fireT = 26; fanShot(x, y + 6, PI / 2, 5, 0.2, 1.8, 's', 'e'); }
    else if (isChar(G->ch, "luma")) {
      fireT = 18;
      shoot(x - 3, y + 6, PI / 2, 2.4, 's', 'c'); shoot(x + 3, y + 6, PI / 2, 2.4, 's', 'c');
      if (n % 3 == 0) { BOpt o; o.homeT = 70; shoot(x, y + 6, aim(*this), 1.4, 'm', 'd', o); }
    } else { fireT = 42; for (int i = 0; i < 6; i++) shoot(x, y + 6 - i * 5, PI / 2, 3.2, 's', 'a'); }
  }
  void onDeath() override;
};
struct FakeQueen : Enemy {
  int slot = 0;
  explicit FakeQueen(const Boss &b) : Enemy(b.x, b.y) { hp = 30; r = 14; score = 500; gems = 6; spr = &SPR.queenFake; cull = false; }
  void update() override {}
  void kill() override {
    if (dead) return;
    ringShot(x, y, 20, 1.4, rnd(TAU), 's', 'e');
    popText(x, y - 20, "FAKE!", 'e', 50);
    sfx("shatter");
    Enemy::kill();
  }
  void draw() override { if (t % 47 >= 4) drawSpr(*spr, x, y, flash > 0); }
};
struct Mirra : Boss {
  vector<shared_ptr<Shard>> shards;
  shared_ptr<Clone> clone;
  vector<shared_ptr<FakeQueen>> fakes;
  int stunT = 0, shuffleT = 0, slot = 1;
  double slots[3] = {W * 0.2, W * 0.5, W * 0.8};
  static constexpr int prismCycle = 144, prismLock = 34, prismFire = 66;
  static constexpr int hallShuffle = 320, cloneOpening = 360, cloneEncoreBreak = 90;
  static constexpr double prismY = 101;
  double targetX = W / 2.0, targetY = H - 36;
  Mirra() : Boss("QUEEN MIRRA", 2000, &SPR.queen,
      {{{"MIRROR WARD", "HER MIRRORS BOUNCE YOUR SHOTS BACK", 300},
        {"DOPPELGANGER", "DESTROY THE CLONE TO BREAK HER SHIELD", 420},
        {"HALL OF MIRRORS", "FAKES FLICKER AND HAVE FLIPPED HEARTS", hallShuffle + 240},
        {"PRISM CROSS", "DODGE AFTER THE SIGHTLINES LOCK", 3 * prismCycle}}}) { homeY = 60; r = 16; }
  shared_ptr<Mirra> self() { return std::static_pointer_cast<Mirra>(shared_from_this()); }
  void spawnClone() {
    clone = spawnT(make_shared<Clone>(self()));
    shielded = true;
    popText(W / 2.0, 90, "MIRROR, MIRROR...", 'e', 80);
  }
  void shuffle() {
    shuffleT = 0;
    fakes.erase(std::remove_if(fakes.begin(), fakes.end(), [](auto &f) { return f->dead; }), fakes.end());
    while (fakes.size() < 2) fakes.push_back(spawnT(make_shared<FakeQueen>(*this)));
    int order[3] = {0, 1, 2};
    std::shuffle(order, order + 3, rngEngine());
    slot = order[0]; fakes[0]->slot = order[1]; fakes[1]->slot = order[2];
    sfx("shatter");
  }
  void phaseStart(int ph) override {
    if (ph == 1) {
      for (auto &s : shards) s->dead = true;
      shards.clear();
      shielded = true;
    } else if (ph == 2) {
      stunT = 0;
      if (clone) clone->dead = true;
      clone.reset();
    } else if (ph == 3) {
      for (auto &f : fakes) f->dead = true;
      fakes.clear();
    }
  }
  static constexpr double prismX(bool right) { return right ? W - 16 : 16; }
  double rayAngle(double x0) const { return angTo(x0, prismY, targetX, targetY); }
  void prismAttack() {
    int frame = ptime % prismCycle;
    const Player &p = G->p;
    if (frame <= prismLock && !p.dead) {
      targetX = p.x;
      targetY = std::max(p.y, prismY + 45);
    }
    if (frame == prismLock) sfx("tink");
    if (frame >= prismFire && frame < prismFire + 30 && (frame - prismFire) % 6 == 0 && !p.dead) {
      BOpt o; o.spr = &SPR.crystals[1]; o.r = 3;
      for (bool right : {false, true}) {
        double x0 = prismX(right);
        shoot(x0, prismY, rayAngle(x0), 3.15, 'm', 'e', o);
      }
      if (frame == prismFire) sfx("shatter");
    }
    if (frame == 122 && canFire(*this)) fanShot(x, y + 12, aim(*this), 5, 0.24, 1.9, 'm', 'c');
  }
  void phaseUpdate(int ph) override {
    if (ph == 0) {
      if (ptime == 1)
        for (int i = 0; i < 3; i++) shards.push_back(spawnT(make_shared<Shard>(self(), i * TAU / 3)));
      sway(0.009, 40);
      BOpt o; o.spr = &SPR.crystals[0]; o.r = 2.5;
      if (ptime % 50 == 0) ringShot(x, y, 14, 1.3, ptime * 0.02, 's', 'c', o);
      if (ptime % 110 == 55 && canFire(*this)) fanShot(x, y + 12, aim(*this), 3, 0.25, 2, 'm', 'e');
    } else if (ph == 1) {
      sway(0.006, 30);
      if (ptime == 1) spawnClone();
      if (clone && !clone->dead) {
        shielded = true;
        BOpt o; o.spr = &SPR.crystals[2]; o.r = 2.5;
        if (ptime % 75 == 0) ringShot(x, y, 10, 0.9, ptime, 's', 'd', o);
      } else if (stunT > 0) {
        shielded = false;
        // Keep the full punish window when it can deal damage. Once that
        // segment is spent, bring the clone back instead of leaving dead air.
        if (segmentSpent()) stunT = std::min(stunT, cloneEncoreBreak);
        --stunT;
      } else spawnClone();
    } else if (ph == 2) {
      if (ptime == 1 || ++shuffleT >= hallShuffle) shuffle();
      auto move = [&](Enemy &q, int s) {
        q.x += (slots[s] - q.x) * 0.07;
        q.y += (homeY + (s == 1 ? 6 : 0) - q.y) * 0.07;
      };
      move(*this, slot);
      for (auto &f : fakes) if (!f->dead) move(*f, f->slot);
      if (shuffleT > 50) {
        BOpt o; o.spr = &SPR.crystals[3]; o.r = 2.5;
        auto fire = [&](Enemy &q) {
          if (ptime % 64 == 0) ringShot(q.x, q.y, 9, 1.2, ptime * 0.03, 's', 'c', o);
          if (ptime % 120 == 60 && canFire(q)) fanShot(q.x, q.y + 12, aim(q), 3, 0.3, 1.8, 's', 'e');
        };
        fire(*this);
        for (auto &f : fakes) if (!f->dead) fire(*f);
      }
    } else {
      sway(0.014, 34);
      y += (homeY - y) * 0.07;
      prismAttack();
    }
  }
  void draw() override {
    Boss::draw();
    if (dying) return;
    int frame = ptime % prismCycle;
    if (phase == 3 && !intro && frame > 0 && frame < prismFire + 30) {
      for (bool right : {false, true}) {
        double x0 = prismX(right), a = rayAngle(x0);
        drawSpr(SPR.crystals[1], x0, prismY, false, frame < prismLock ? 0.65 : 1);
        if (frame >= prismFire) continue;
        Col col = withA(PAL('e'), frame < prismLock ? 0.38 : 0.85);
        double dx = std::cos(a), dy = std::sin(a);
        for (int d = 9; d < 290; d += 9) {
          int tx = jr(x0 + dx * d), ty = jr(prismY + dy * d);
          if (tx < 0 || tx >= W || ty >= H) break;
          fillRect(tx, ty, 1, 2, col);
        }
      }
    }
    if (shielded) pxRing(x, y, 24 + (t % 8 < 4 ? 1 : 0), PAL(t % 4 < 2 ? 'e' : 'c'), 2.5);
    if (stunT > 0)
      for (int i = 0; i < 3; i++) {
        double a = t * 0.1 + i * TAU / 3;
        fillRect(jr(x + std::cos(a) * 12), jr(y - 22 + std::sin(a) * 3), 2, 2, PAL('a'));
      }
  }
};
Clone::Clone(shared_ptr<Mirra> b) : Enemy(W - G->p.x, -10), boss(b) {
  hp = 90; r = 6; score = 1500; gems = 8; cull = false;
  static std::map<string, Spr> cache;
  auto it = cache.find(G->ch->id);
  if (it == cache.end()) it = cache.emplace(G->ch->id, cloneSprite(*G->ch->spr)).first;
  spr = &it->second;
}
void Clone::onDeath() {
  auto b = boss.lock();
  if (!b || b->dying) return;
  b->stunT = Mirra::cloneOpening;
  b->shielded = false;
  b->damage(150);
  explode(b->x, b->y, 24, {'e', 'c', '7'}, 3);
  sfx("shatter");
  popText(b->x, b->y + 26, "SHIELD DOWN!", 'a', 90);
}
