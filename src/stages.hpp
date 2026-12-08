// Stage timelines.
#pragma once
#include "bosses.hpp"

namespace {
ScriptEntry S(double sec, std::function<void()> fn) { return {jr(sec * 60), false, std::move(fn)}; }
template <class T, class... A> void sp(A... a) { spawn(make_shared<T>(a...)); }
void bossEntry(vector<ScriptEntry> &s, double sec, std::function<EP()> make) {
  s.push_back({jr(sec * 60), true, [] {
    G->warnT = 210;
    Audio.play(stageScore().warning, Quantize::Beat);
    sfx("warn");
  }});
  s.push_back(S(sec + 3.5, [make] {
    G->boss = std::static_pointer_cast<Boss>(spawn(make()));
    // Maestro takes over on his first attack beat instead of running a second clock.
    if (!G->boss->conductsScore()) Audio.play(stageScore().boss[0], Quantize::Beat);
  }));
}

ScriptEntry musicChange(double sec, int chapter) {
  return S(sec, [chapter] { Audio.play(stageScore().flight[chapter]); });
}

Path braid(bool left) {
  return [left](int t, double &x, double &y) {
    x = W / 2.0 + (left ? -49 : 49) * std::cos(t * PI / 66);
    y = -12 + 2.0 * t;
    return y <= H + 12;
  };
}
struct GatePiece : Zippy {
  GatePiece(const Path &p, int delay, int chain, ZippyFire fire) : Zippy(p, delay, chain, fire) { hp = 10; r = 16; }
  void draw() override {
    if (!hittable) return;
    double hull = r * 0.75 + 1.5;
    pxCircle(x, y, hull, hexc(0x30264c));
    pxRing(x, y, hull, PAL(flash ? '7' : 'd'), 2);
    Zippy::draw();
  }
};
// A solid row of ships, with two missing lanes. Firing can widen the route.
void crystalGate(int firstOpenLane, double speed) {
  sfx("gate");
  formation<GatePiece>(5, 0, ZippyFire::Silent, [=](int i) -> Path {
    double laneX = 15 + 25 * (i + (i >= firstOpenLane ? 2 : 0));
    return [=](int t, double &x, double &y) {
      x = laneX;
      y = -12 + speed * t;
      return y <= H + 12;
    };
  });
}

// A visible cue before each of the concert's alternating riffs.
struct NoteCue : Enemy {
  static constexpr int windup = 42;
  bool left;
  int notes;
  NoteCue(bool fromLeft, double depth, int count = 3)
      : Enemy(fromLeft ? 32 : W - 32, depth), left(fromLeft), notes(count) {
    hittable = contact = cull = false;
    spr = &SPR.notes[left ? 2 : 1];
  }
  void update() override {
    if (t < windup) return;
    if (canFire(*this)) {
      BOpt o; o.spr = spr; o.r = 2.5;
      fanShot(x, y, left ? 1.05 : PI - 1.05, notes, 0.23, 2.05, 's', left ? 'c' : 'e', o);
      sfx("note", left ? 72 : 79);
    }
    dead = true;
  }
  void draw() override {
    double f = t / double(windup);
    Col col = PAL(left ? 'c' : 'e');
    pxRing(x, y, lerp(12, 5, f), withA(col, lerp(0.4, 0.9, f)), 2.8);
    drawSpr(*spr, x, y, false, lerp(0.5, 1, f));
  }
};
}  // namespace

const char *stageName(int n) {
  static const char *names[3] = {"CANDY NEBULA", "CLOUD CONCERT", "CRYSTAL PALACE"};
  return names[std::clamp(n, 0, 2)];
}

vector<ScriptEntry> stageScript(int n) {
  using namespace Paths;
  vector<ScriptEntry> s;
  // Reinforcements join the authored EASY timeline from the given difficulty up (1 NORMAL, 2 HARD, 3 PANIC).
  auto reinforce = [&](int level, vector<ScriptEntry> waves) {
    if (G->diff >= level) s.insert(s.end(), waves.begin(), waves.end());
  };
  if (n == 0) {
    s = {
        S(1, [] { chain(6, snake(16, 8, 1.6), 10, true); }),
        S(3.8, [] { chain(6, snake(164, -8, 1.6), 10, true); }),
        S(6.5, [] { sp<TaffyJack>(true); }),
        S(11.5, [] { sp<Puffer>(62.0, 105.0); }),
        S(16.5, [] { ToggleTwin::spawnPair(90, 70, 0); }),
        S(22.5, [] { sp<EchoBell>(141.0, 91.0); }),
        // The mine line spans both Puffers: one well-placed shot can take out the lane.
        S(28.5, [] { sp<Puffer>(46.0, 104.0); sp<Puffer>(136.0, 116.0); }),
        musicChange(29, 1),
        S(30, [] {
          showTip("DOMINO RUN: SHOOT ONE MINE");
          for (int i = 0; i < 5; i++) sp<Mine>(29.0 + i * 29, 98.0 + i * 5);
        }),
        S(36, [] { sp<Dicey>(94.0); }),
        S(41.5, [] { sp<Pinata>(true); }),
        S(42, [] { chain(5, swoop(false, 125, 155), 14); }),
        S(50, [] { sp<TaffyJack>(true); showTip("TAFFY SWITCHBACK: CHANGE SIDES"); }),
        S(52, [] { sp<TaffyJack>(false); }),
        musicChange(57, 2),
        S(58, [] { sp<Minelayer>(true, 78.0); }),
        S(64, [] {
          chain(6, braid(true), 12, true);
          chain(6, braid(false), 12, true);
          showTip("SUGAR BRAID: CLEAR ONE STRAND FOR POWER");
        }),
        S(69, [] { sp<Puffer>(32.0, 106.0); }),
        S(70.4, [] { sp<Puffer>(90.0, 133.0); }),
        S(71.8, [] { sp<Puffer>(148.0, 106.0); }),
        S(75, [] { sp<Dicey>(90.0, 56.0); }),
    };
    reinforce(1, {
        S(9, [] { chain(5, snake(90, 34, 1.7), 10); }),
        S(25.5, [] { sp<Puffer>(150.0, 80.0); }),
        S(46, [] { chain(5, swoop(true, 150, 160), 12); }),
        S(61, [] { sp<Dicey>(40.0, 60.0); }),
    });
    reinforce(2, {
        S(14, [] { chain(5, loop(30), 12); }),
        S(33.5, [] { sp<EchoBell>(40.0, 70.0); }),
        S(55, [] { chain(6, snake(150, -12, 1.8), 10); }),
    });
    reinforce(3, {
        S(19.5, [] { sp<Puffer>(30.0, 90.0); sp<Puffer>(150.0, 90.0); }),
        S(38.5, [] { chain(6, swoop(false, 190, 170), 10); }),
        S(78, [] { sp<EchoBell>(90.0, 70.0); }),
    });
    bossEntry(s, 83, [] { return EP(make_shared<GumballBoss>()); });
  } else if (n == 1) {
    s = {
        S(1, [] { showTip("CALL AND RESPONSE: WATCH THE NOTE CUES"); sp<NoteCue>(true, 74.0); }),
        S(2.05, [] { sp<NoteCue>(false, 74.0); }),
        S(3.1, [] { sp<NoteCue>(true, 94.0); }),
        S(4.65, [] { sp<NoteCue>(false, 94.0, 4); }),
        S(5.1, [] { chain(6, loop(88), 14); }),
        S(9, [] { sp<Copycat>(60.0); }),
        S(14, [] { sp<EchoBell>(52.0, 84.0); }),
        S(18.5, [] { sp<Boo>(108.0); }),
        S(24, [] { ToggleTwin::spawnPair(90, 96, 1); }),
        S(29.5, [] { sp<Spinshell>(90.0); }),
        musicChange(30, 1),
        // Let each Rammer line up behind a Splitter instead of adding random charges.
        S(35, [] { sp<Splitter>(44.0, 102.0); sp<Splitter>(136.0, 75.0); }),
        S(35.4, [] { sp<Rammer>(44.0, 48.0); showTip("BAIT THE CHARGE THROUGH THE SPLITTERS"); }),
        S(37.2, [] { sp<Rammer>(136.0, 48.0); }),
        S(45, [] { sp<Pinata>(true); }),
        musicChange(51, 2),
        S(53, [] { showTip("COUNTERPOINT: FIND SPACE BETWEEN RIFFS"); sp<NoteCue>(false, 72.0, 4); }),
        S(54.1, [] { sp<NoteCue>(true, 92.0, 4); }),
        S(55.2, [] { sp<NoteCue>(true, 72.0); sp<NoteCue>(false, 106.0); }),
        S(60, [] { sp<Spinshell>(120.0, 90.0); }),
        S(65.5, [] { chain(6, swoop(true, 154, 140), 8, true); }),
        S(67.5, [] { sp<EchoBell>(134.0, 75.0); }),
        S(74, [] { sp<Boo>(58.0); sp<Copycat>(126.0, 66.0); }),
        S(78, [] { chain(6, swoop(false, 218, 166), 8, true); }),
    };
    reinforce(1, {
        S(11.5, [] { chain(5, loop(150), 12); }),
        S(27, [] { sp<Puffer>(40.0, 90.0); }),
        S(41, [] { sp<Splitter>(90.0); }),
        S(57.5, [] { chain(5, snake(30, 14, 1.7), 10); }),
    });
    reinforce(2, {
        S(21, [] { sp<Copycat>(140.0, 60.0); }),
        S(48.5, [] { sp<Boo>(140.0); }),
        S(70.5, [] { sp<Splitter>(60.0); }),
    });
    reinforce(3, {
        S(16, [] { sp<Dicey>(40.0, 70.0); }),
        S(62.5, [] { sp<EchoBell>(50.0, 80.0); }),
        S(81, [] { chain(6, loop(30), 12); }),
    });
    bossEntry(s, 86, [] { return EP(make_shared<Maestro>()); });
  } else {
    s = {
        S(1.5, [] { crystalGate(1, 2.42); showTip("CRYSTAL GATES: FOLLOW THE OPEN LANES"); }),
        S(2.85, [] { crystalGate(4, 2.42); }),
        S(4.2, [] { crystalGate(2, 2.42); }),
        // The Puffers burst inside the collector's reach if left alive.
        S(8.5, [] { sp<Magnetron>(90.0, 105.0, Magnetron::bankCharge); }),
        S(9.7, [] { sp<Puffer>(45.0, 98.0); }),
        S(10.6, [] { sp<Puffer>(135.0, 112.0); showTip("MAGNET BANK: LET THE PUFFERS BURST"); }),
        S(18.5, [] { sp<TaffyJack>(false); }),
        S(25, [] { sp<Copycat>(72.0, 68.0); sp<EchoBell>(140.0, 90.0); }),
        musicChange(29, 1),
        S(31, [] { crystalGate(4, 2.8); showTip("CUT A GAP IF THE OPEN LANE IS TOO FAR"); }),
        S(32.4, [] { crystalGate(1, 2.8); }),
        S(39, [] { sp<Pinata>(false); }),
        S(46, [] { sp<Spinshell>(77.0, 106.0); sp<Minelayer>(false, 98.0); }),
        S(54, [] { ToggleTwin::spawnPair(90, 85, 1); }),
        S(61, [] { sp<Splitter>(90.0, 102.0); sp<Rammer>(90.0, 49.0); }),
        musicChange(63, 2),
        S(67, [] { sp<Magnetron>(90.0, 115.0); }),
        S(69.5, [] { crystalGate(4, 2.62); showTip("GATE GAUNTLET: PICK YOUR EXIT EARLY"); }),
        S(70.75, [] { crystalGate(1, 2.62); }),
        S(72, [] { crystalGate(3, 2.62); }),
        S(74.5, [] { sp<Dicey>(133.0, 54.0); }),
    };
    // Stage 3 reinforcements stay clear of the crystal gate runs.
    reinforce(1, {
        S(13, [] { chain(6, swoop(true, 150, 170), 10); }),
        S(22, [] { sp<Splitter>(50.0); }),
        S(42, [] { sp<Boo>(60.0); }),
        S(57.5, [] { chain(6, snake(150, -12, 1.8), 10); }),
    });
    reinforce(2, {
        S(15.5, [] { sp<Rammer>(130.0, 50.0); }),
        S(49.5, [] { sp<EchoBell>(40.0, 80.0); }),
        S(64, [] { sp<Copycat>(40.0, 60.0); }),
    });
    reinforce(3, {
        S(20, [] { sp<Dicey>(140.0, 60.0); }),
        S(51.5, [] { sp<Spinshell>(140.0, 70.0); }),
        S(78, [] { chain(6, loop(150), 12); }),
    });
    bossEntry(s, 85, [] { return EP(make_shared<Mirra>()); });
  }
  // The runner walks entries in time order, so slot reinforcements in among the authored ones.
  std::stable_sort(s.begin(), s.end(), [](const ScriptEntry &a, const ScriptEntry &b) { return a.t < b.t; });
  return s;
}
