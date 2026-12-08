// STARPOP PANIC! — native SDL2 build: states, rendering, HUD, menus, window, main loop.
#include "stages.hpp"
#include "records.hpp"

enum State { ST_TITLE, ST_PLAY, ST_PAUSE, ST_OVER, ST_WIN, ST_RESULTS, ST_SCORES, ST_REPLAYS, ST_MUSIC, ST_SETTINGS };
State state = ST_TITLE;
int stateT = 0, sel = 0, menuSel = 0;
bool running = true;
SDL_Window *win = nullptr;
struct { string text; int t = 0; } toast;
ArcadeRecords Records;
std::optional<ReplayData> recording;
std::optional<Playhead> playback;
int lastRank = 0;
int diffSel = 0, scoreDiff = 0;  // Difficulty picked on the title; table shown on the high score page.

struct MusicPlayer {
  static constexpr int pageSize = 7;
  const Soundtrack *pack = nullptr;
  vector<const Cue *> tracks;
  int selected = 0, playing = 0;
  bool paused = false, repeatOne = false;

  int count() const { return int(tracks.size()); }
  int wrap(int index) const { return (index + count()) % count(); }
  int pages() const { return (count() + pageSize - 1) / pageSize; }
  int page() const { return selected / pageSize; }

  void open(const Soundtrack &score) {
    if (pack != &score) {
      pack = &score;
      tracks = {&score.title, &score.records};
      for (const auto &stage : score.stages) {
        for (const auto &cue : stage.flight) tracks.push_back(&cue);
        tracks.push_back(&stage.warning);
        for (const auto &cue : stage.boss) tracks.push_back(&cue);
        tracks.push_back(&stage.clear);
      }
      tracks.push_back(&score.victory);
      tracks.push_back(&score.defeat);
      playing = 0;
    }
    play(playing);
  }
  void play(int index) {
    playing = selected = index;
    paused = false;
    Audio.listen(tracks.data(), tracks.size(), playing, repeatOne);
  }
  void followTransport() {
    const auto t = Audio.transport();
    if (!t.cue && !t.pending) return;  // still let the list be browsed without an audio device
    const int index = int(t.playlistIndex);
    if (selected == playing) selected = index;
    playing = index;
  }
  void changePage(int direction) {
    selected = (page() + direction + pages()) % pages() * pageSize;
  }
  void togglePause() { paused = !paused; Audio.holdPlaylist(paused); }
  void activate(int index) { if (index == playing) togglePause(); else play(index); }
  void toggleRepeat() { repeatOne = !repeatOne; Audio.repeatTrack(repeatOne); }
} Music;

void setState(State s) {
  if (state == ST_PAUSE || s == ST_PAUSE) Audio.pause(s == ST_PAUSE);
  state = s; stateT = 0; menuSel = 0;
  if (s == ST_SCORES) scoreDiff = diffSel;
  switch (s) {
    case ST_TITLE: Audio.play(soundtrack().title, Quantize::Beat); break;
    case ST_SCORES: case ST_REPLAYS: Audio.play(soundtrack().records, Quantize::Beat); break;
    case ST_WIN: Audio.play(soundtrack().victory, Quantize::Beat); break;
    case ST_OVER: case ST_RESULTS: Audio.play(soundtrack().defeat, Quantize::Beat); break;
    case ST_MUSIC: Music.open(soundtrack()); break;
    default: break;
  }
}
void showToast(const string &s) { toast.text = s; toast.t = 120; }
bool practiceMode() {
  return DBG.god || DBG.autoplay || DBG.boss || DBG.stage != 0 || DBG.speed != 1 || DBG.sim > 0 || !DBG.shot.empty();
}
void beginFlight(int ci, uint32_t seed, int diff, int lives, bool practice) {
  Input.dragX = Input.dragY = 0;
  sel = ci; lastRank = 0; toast.t = 0;
  sfx("start");
  newRun(ci, seed, diff, lives, practice);
  setState(ST_PLAY);
}
void startGame(int ci, uint32_t seed = std::random_device{}()) {
  playback.reset();
  bool practice = practiceMode();
  if (practice) recording.reset();
  else {
    ReplayData run;
    run.info.seed = seed;
    run.info.pilot = ci;
    run.info.difficulty = diffSel;
    run.info.lives = Records.settings.lives;
    recording = std::move(run);
  }
  beginFlight(ci, seed, diffSel, Records.settings.lives, practice);
}
void archiveRun(RunEnd end) {
  if (!recording) return;
  ReplayInfo &info = recording->info;
  info.end = end;
  info.stage = G->stage; info.score = G->score; info.continues = G->continues;
  if (end != RunEnd::Quit && G->continues == 0)
    lastRank = Records.submit({G->score, G->ci, G->stage, G->diff, G->reserves, end == RunEnd::Clear});
  bool replaySaved = info.ticks == 0 || Records.saveReplay(*recording);
  if (lastRank < 0) showToast(replaySaved ? "HIGH SCORE NOT SAVED" : "ARCADE RECORDS NOT SAVED");
  else if (!replaySaved) showToast(info.ticks > REPLAY_TICK_LIMIT ? "REPLAY TOO LONG TO SAVE" : "REPLAY NOT SAVED");
  recording.reset();
}
void openArcade(State s) {
  G.reset(); playback.reset(); setState(s);
}
void quitToTitle() {
  toast.t = 0;
  archiveRun(state == ST_OVER ? RunEnd::Over : RunEnd::Quit);
  openArcade(ST_TITLE);
}
void startReplay(const ReplayInfo &info) {
  auto data = Records.openReplay(info);
  if (!data) { showToast("REPLAY COULD NOT BE READ"); return; }
  playback.emplace(Playhead{std::move(*data)});
  beginFlight(info.pilot, info.seed, info.difficulty, info.lives, false);
}
void endPlayback(RunEnd end) {
  const ReplayInfo &info = playback->data.info;
  bool matched = playback->done() && info.end == end && info.score == G->score &&
                 info.stage == G->stage && info.continues == G->continues;
  openArcade(ST_REPLAYS);
  showToast(matched ? "REPLAY FINISHED" : "REPLAY OUT OF SYNC");
}
void reachResult(RunEnd end) {
  if (end == RunEnd::Over && G->continues < CONTINUE_LIMIT && (!playback || playback->nextIsContinue())) {
    setState(ST_OVER);
  } else if (playback) {
    endPlayback(end);
  } else {
    archiveRun(end);
    setState(end == RunEnd::Clear ? ST_WIN : ST_RESULTS);
  }
}
void setPause(bool on) {
  if (on && state == ST_PLAY) { setState(ST_PAUSE); sfx("pause"); }
  else if (!on && state == ST_PAUSE) {
    Input.dragX = Input.dragY = 0;
    setState(ST_PLAY); sfx("resume");
  }
}

// ---------- Window: fullscreen + orientation ----------
bool isFullscreen() { return SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN_DESKTOP; }
void fitWindow() {
  if (isFullscreen()) return;
  SDL_Rect usable;
  SDL_GetDisplayUsableBounds(SDL_GetWindowDisplayIndex(win), &usable);
  bool vertical = View.mode == ORIENT_VERTICAL;
  int lw = vertical ? W : H, lh = View.screenHeight(!vertical);
  int s = std::max(1, std::min((usable.w - 40) / lw, (usable.h - 60) / lh));
  SDL_SetWindowSize(win, lw * s, lh * s);
  SDL_SetWindowPosition(win, SDL_WINDOWPOS_CENTERED_DISPLAY(SDL_GetWindowDisplayIndex(win)), SDL_WINDOWPOS_CENTERED_DISPLAY(SDL_GetWindowDisplayIndex(win)));
}
void cycleOrientation() {
  View.mode = (View.mode + 1) % 3;
  if (View.mode != ORIENT_AUTO) fitWindow();
  View.layout(win);
  const char *names[3] = {"AUTO (FOLLOWS WINDOW SHAPE)", "VERTICAL", "HORIZONTAL"};
  showToast(string("SCREEN: ") + names[View.mode]);
}
void toggleFullscreen() {
  SDL_SetWindowFullscreen(win, isFullscreen() ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
  View.layout(win);
}

// ---------- Generic vertical button menu ----------
struct Rect { int x, y, w, h; };
bool hit(const Rect &r, double x, double y) { return x >= r.x && x < r.x + r.w && y >= r.y && y < r.y + r.h; }
vector<Rect> menuRects(int n, int y0, int gap = 17, int w = 110) {
  int h = 13, x = (View.SW - w) / 2;
  vector<Rect> out;
  for (int i = 0; i < n; i++) out.push_back({x, y0 + i * gap, w, h});
  return out;
}
template <class F> void updateMenu(const vector<Rect> &rects, F cb) {
  int n = (int)rects.size();
  if (Input.pressed(A_UP) || Input.pressed(A_LEFT)) { menuSel = (menuSel + n - 1) % n; sfx("select"); }
  if (Input.pressed(A_DOWN) || Input.pressed(A_RIGHT)) { menuSel = (menuSel + 1) % n; sfx("select"); }
  if (Input.pressed(A_CONFIRM)) { sfx("confirm"); cb(menuSel); return; }
  for (auto &ev : Input.events) {
    if (ev.type != 1) continue;
    for (int i = 0; i < n; i++) if (hit(rects[size_t(i)], ev.x, ev.y)) { sfx("confirm"); menuSel = i; cb(i); return; }
  }
}
void drawBox(int x, int y, int w, int h, Col fill, Col border) {
  fillRect(x, y, w, h, fill);
  fillRect(x, y, w, 1, border); fillRect(x, y + h - 1, w, 1, border); fillRect(x, y, 1, h, border); fillRect(x + w - 1, y, 1, h, border);
}
void drawMenu(const vector<string> &labels, const vector<Rect> &rects) {
  for (size_t i = 0; i < labels.size(); i++) {
    const Rect &r = rects[i];
    bool on = (int)i == menuSel;
    drawBox(r.x, r.y, r.w, r.h, on ? PAL('2') : rgba(29, 43, 83, 0.85), PAL(on ? 'e' : '5'));
    drawText((on ? "> " : "") + labels[i] + (on ? " <" : ""), r.x + r.w / 2.0, r.y + 4, PAL(on ? '7' : '6'), {CENTER});
  }
}

// ---------- Title / pilot select ----------
vector<Rect> titleCards() {
  vector<Rect> out;
  constexpr int offset = View.railHeight / 2;
  for (int i = 0; i < 3; i++) out.push_back(View.land ? Rect{8 + i * 104, 42 + offset, 96, 92} : Rect{8, 78 + offset + i * 62, 164, 56});
  return out;
}
constexpr std::array titleMenus{std::pair{ST_SCORES, "HIGH SCORES"}, std::pair{ST_REPLAYS, "REPLAYS"},
                                std::pair{ST_MUSIC, "MUSIC"}, std::pair{ST_SETTINGS, "SETTINGS"}};
constexpr int pilotChoices = std::size(CHARS), diffChoice = pilotChoices + titleMenus.size(), titleChoices = diffChoice + 1;
// Each link is sized to its label so all of them fit the narrow vertical screen.
std::array<Rect, titleMenus.size()> titleLinks() {
  constexpr int pad = 9, gap = 4;
  int total = -gap;
  for (const auto &m : titleMenus) total += textW(m.second) + pad + gap;
  int x = (View.SW - total) / 2, y = View.land ? 198 : 331;
  std::array<Rect, titleMenus.size()> rects;
  for (size_t i = 0; i < rects.size(); i++) {
    rects[i] = {x, y, textW(titleMenus[i].second) + pad, 13};
    x += rects[i].w + gap;
  }
  return rects;
}
// Difficulty selector; the best score for that difficulty sits to its right.
constexpr int diffBoxW = 60, diffHiGap = 6;
Rect titleDifficulty() {
  int x = (View.SW - diffBoxW - diffHiGap - textW("HI 00000000")) / 2;
  return {x, (View.land ? 28 : 61) + View.railHeight / 2, diffBoxW, 11};
}
void changeDifficulty(int step) {
  diffSel = (diffSel + step + DIFFICULTY_COUNT) % DIFFICULTY_COUNT;
  sfx("select");
}
void chooseTitle(int choice) {
  toast.t = 0;
  if (choice < pilotChoices) startGame(choice);
  else if (choice == diffChoice) changeDifficulty(1);
  else {
    State page = titleMenus[choice - pilotChoices].first;
    if (page != ST_MUSIC) sfx("confirm");
    openArcade(page);
  }
}
void updateTitle() {
  BG.update(1);
  if (Input.pressed(A_BACK)) { running = false; return; }
  bool onDiff = sel == diffChoice;  // Left/right adjust the selector; up/down leave it.
  if (Input.pressed(A_UP) || (!onDiff && Input.pressed(A_LEFT))) { sel = (sel + titleChoices - 1) % titleChoices; sfx("select"); }
  else if (Input.pressed(A_DOWN) || (!onDiff && Input.pressed(A_RIGHT))) { sel = (sel + 1) % titleChoices; sfx("select"); }
  else if (Input.pressed(A_LEFT)) changeDifficulty(-1);
  else if (Input.pressed(A_RIGHT)) changeDifficulty(1);
  if (Input.pressed(A_CONFIRM)) { chooseTitle(sel); return; }
  auto cards = titleCards();
  auto links = titleLinks();
  Rect diffBox = titleDifficulty();
  for (auto &ev : Input.events) {
    if (ev.type != 1) continue;
    for (int i = 0; i < pilotChoices; i++) if (hit(cards[i], ev.x, ev.y)) { chooseTitle(i); return; }
    for (size_t i = 0; i < links.size(); i++) if (hit(links[i], ev.x, ev.y)) { sel = pilotChoices + int(i); chooseTitle(sel); return; }
    if (hit(diffBox, ev.x, ev.y)) { sel = diffChoice; changeDifficulty(ev.x < diffBox.x + diffBox.w / 2 ? -1 : 1); return; }
  }
}
// Ship sprite in screen space, rotated to match the play orientation.
void drawShipScreen(const Spr &s, double x, double y, int sc) {
  SDL_Rect d{jr(x - s.w * sc / 2.0), jr(y - s.h * sc / 2.0), s.w * sc, s.h * sc};
  SDL_RenderCopyEx(R, s.img, nullptr, &d, View.land ? 90 : 0, nullptr, SDL_FLIP_NONE);
}
void renderTitleScreen() {
  int SW = View.SW, SH = View.SH;
  bool land = View.land;
  constexpr int offset = View.railHeight / 2;
  fillRect(0, 0, SW, SH, rgba(0, 0, 0, 0.35));
  auto word = [&](const string &s, int y, int sc, int off) {
    int x = jr(SW / 2.0 - textW(s, sc) / 2.0);
    for (size_t i = 0; i < s.size(); i++) {
      Col c = PAL("eacb98"[(i + off + stateT / 8) % 6]);
      drawText(string(1, s[i]), x + int(i) * 4 * sc, y + jr(std::sin(stateT * 0.08 + i * 0.6) * 2), c, {LEFT, sc});
    }
  };
  if (land) word("STARPOP PANIC!", 10 + offset, 3, 0);
  else { word("STARPOP", 16 + offset, 3, 0); word("PANIC!", 40 + offset, 3, 3); }
  {
    Rect d = titleDifficulty();
    bool on = sel == diffChoice;
    const DifficultyDef &df = DIFFICULTIES[diffSel];
    drawBox(d.x, d.y, d.w, d.h, on ? rgba(126, 37, 83, 0.8) : rgba(29, 43, 83, 0.8), on && stateT % 30 < 20 ? PAL(df.col) : PAL('5'));
    drawText("<", d.x + 3, d.y + 3, PAL(on ? '7' : '6'));
    drawText(">", d.x + d.w - 3, d.y + 3, PAL(on ? '7' : '6'), {RIGHT});
    drawText(df.name, d.x + d.w / 2.0, d.y + 3, PAL(df.col), {CENTER});
    char hi[32]; std::snprintf(hi, sizeof hi, "HI %08lld", Records.best(diffSel));
    drawText(hi, d.x + d.w + diffHiGap, d.y + 3, PAL('6'));
  }
  auto cards = titleCards();
  for (int i = 0; i < 3; i++) {
    const CharDef &ch = CHARS[i];
    const Rect &r = cards[size_t(i)];
    bool on = i == sel;
    Col col = PAL(ch.col);
    drawBox(r.x, r.y, r.w, r.h, on ? rgba(126, 37, 83, 0.8) : rgba(29, 43, 83, 0.8), on && stateT % 30 < 20 ? col : PAL('5'));
    int bob = on ? jr(std::sin(stateT * 0.15) * 2) : 0;
    const char descCol[3] = {'6', 'a', '7'};
    if (land) {
      drawShipScreen(*ch.spr, r.x + r.w / 2.0 + bob, r.y + 18, 2);
      drawText(ch.name, r.x + r.w / 2.0, r.y + 36, col, {CENTER, 2});
      for (int k = 0; k < 3; k++) drawText(ch.desc[k], r.x + r.w / 2.0, r.y + 54 + k * 9, PAL(descCol[k]), {CENTER});
    } else {
      drawShipScreen(*ch.spr, r.x + 22, r.y + r.h / 2.0 + bob, 2);
      drawText(ch.name, r.x + 46, r.y + 7, col, {LEFT, 2});
      for (int k = 0; k < 3; k++) drawText(ch.desc[k], r.x + 46, r.y + 22 + k * 9, PAL(descCol[k]));
    }
  }
  vector<string> lines;
  bool blinkOn = stateT % 60 < 40;
  string prompt = !blinkOn ? "" : sel == diffChoice ? "LEFT/RIGHT: DIFFICULTY" : "ENTER OR Z TO SELECT";
  if (Input.usingTouch) lines = {"TAP A PILOT TO LAUNCH!", "DRAG ANYWHERE TO MOVE", "TAP SP (OR A 2ND FINGER) = SPECIAL",
                                 "TAP < > TO CHANGE DIFFICULTY"};
  else if (land) lines = {"ARROWS/WASD MOVE - SHIFT FOCUS - X/SPACE SPECIAL", "AUTO-FIRE ON - F2 ROTATE - F11 FULLSCREEN - ESC QUIT", prompt};
  else lines = {"ARROWS/WASD: MOVE   SHIFT: FOCUS", "X/SPACE: SPECIAL   AUTO-FIRE ON", "F2 ROTATE  F11 FULLSCREEN  ESC QUIT", prompt};
  int y0 = (land ? 140 : 266) + offset;
  for (size_t i = 0; i < lines.size(); i++)
    drawText(lines[i], SW / 2.0, y0 + int(i) * 9, PAL(i + 1 == lines.size() && !Input.usingTouch ? 'a' : '6'), {CENTER});
  auto links = titleLinks();
  for (size_t i = 0; i < links.size(); i++) {
    const auto &r = links[i];
    bool on = sel == pilotChoices + int(i);
    drawBox(r.x, r.y, r.w, r.h, PAL(on ? '2' : '1'), PAL(on ? 'e' : '5'));
    drawText(titleMenus[i].second, r.x + r.w / 2, r.y + 4, PAL(on ? '7' : '6'), {CENTER});
  }
  drawText(string("SOUNDTRACK: ") + soundtrack().name, SW / 2.0, SH - 7, PAL('6'), {CENTER});
}

// ---------- Play ----------
Rect spBtn() { return {View.SW - 36, View.SH - View.bottomRail, 36, View.bottomRail}; }
Rect pauseBtn() { return {View.SW - 16, 0, 16, 9}; }

void updateShots() {
  bool frozen = G->freeze > 0;
  for (auto &s : G->ps) {
    if (s.dead) continue;
    if (s.homing) {
      if (!s.tg || s.tg->dead || (G->t + s.id) % 12 == 0) s.tg = nearestEnemy(s.x, s.y, 220);
      double sp = std::min(7.0, std::hypot(s.vx, s.vy) + 0.15), a = std::atan2(s.vy, s.vx);
      if (s.tg) a += clampd(angDiff(angTo(s.x, s.y, s.tg->x, s.tg->y), a), -0.15, 0.15);
      s.vx = std::cos(a) * sp; s.vy = std::sin(a) * sp;
    }
    s.x += s.vx; s.y += s.vy;
    if (s.y < -12 || s.y > H + 12 || s.x < -12 || s.x > W + 12) { s.dead = true; continue; }
    size_t n = G->enemies.size();
    for (size_t i = 0; i < n; i++) {
      EP e = G->enemies[i];
      if (e->dead || !e->hittable || e->y < -4) continue;
      double rr = e->r + s.r;
      if (d2(s.x, s.y, e->x, e->y) >= rr * rr) continue;
      if (s.pierce) {
        if (std::find(s.hits.begin(), s.hits.end(), e->uid) != s.hits.end()) continue;
        s.hits.push_back(e->uid);
      }
      int res = e->onShot(s);
      if (res == R_PASS) continue;
      if (res == R_REFLECT) { s.dead = true; break; }
      spark(s.x, s.y - 2, res == R_BLOCK ? '6' : 'a', 1);
      if (!s.pierce || res == R_BLOCK) { s.dead = true; break; }
    }
    if (frozen && !s.dead)
      for (auto &b : G->eb)
        if (!b.dead && d2(s.x, s.y, b.x, b.y) < (b.r + 4) * (b.r + 4)) {
          bulletToGem(b); sfx("gem");
          if (!s.pierce) { s.dead = true; break; }
        }
  }
  compact(G->ps);
}

FlightInput readFlight(bool special) {
  FlightInput input{0, 0, Input.held(A_FOCUS), special};
  double dx, dy;
  Input.takeDrag(dx, dy);
  if (G->p.dead) return {};
  if (DBG.autoplay) {
    input.special = autopilot(input.x, input.y) || input.special;
  } else {
    double ax, ay, wx, wy, speed = input.focus ? 1.1 : 2.3;
    Input.axis(ax, ay);
    View.s2wVec(ax, ay, wx, wy);
    input.x = wx * speed; input.y = wy * speed;
    View.s2wVec(dx, dy, wx, wy);
    input.x += wx * 1.35; input.y += wy * 1.35;
  }
  return input;
}
void simulateFlight(const FlightInput &input) {
  Game &g = *G;
  g.t++;
  updatePlayer(input);
  bool frozen = g.freeze > 0;
  if (!frozen && !g.boss) {
    g.st++;
    while (g.si < g.script.size() && g.script[g.si].t <= g.st) g.script[g.si++].fn();
  }
  BG.update(frozen ? 0.1 : 1);
  updateShots();
  Player &p = g.p;
  size_t n = g.enemies.size();
  for (size_t i = 0; i < n; i++) {
    EP e = g.enemies[i];
    if (e->dead) continue;
    if (!frozen) e->step(); else if (e->flash > 0) e->flash--;
    if (e->contact && !e->dead && !p.dead && e->y > 0) {
      double rr = e->r * 0.75 + 1.5;
      if (d2(e->x, e->y, p.x, p.y) < rr * rr) playerHit();
    }
  }
  compactP(g.enemies);
  if (g.boss && g.boss->dead) g.boss.reset();
  updateBullets();
  updateItems();
  updateFx();
  if (g.freeze > 0 && --g.freeze == 0) sfx("unfreeze");
  if (g.shield > 0) g.shield--;
  if (g.shake > 0) g.shake = std::max(0.0, g.shake - 0.6);
  if (g.mineComboT > 0) g.mineComboT--;
  if (g.warnT > 0) g.warnT--;
  if (g.tip.t > 0) g.tip.t--;
  if (g.clearT > 0 && --g.clearT == 0) {
    if (g.stage < STAGE_COUNT - 1) startStage(g.stage + 1);
    else reachResult(RunEnd::Clear);
    return;
  }
  if (g.overT > 0 && --g.overT == 0) reachResult(RunEnd::Over);
}

void updatePlay() {
  if (Input.pressed(A_PAUSE)) { setPause(true); return; }
  bool special = Input.pressed(A_SPECIAL);
  for (auto &ev : Input.events) {
    if (ev.type != 0 || !Input.usingTouch) continue;
    if (hit(pauseBtn(), ev.x, ev.y)) { Input.markButton(ev.id); setPause(true); return; }
    if (!playback && (hit(spBtn(), ev.x, ev.y) || ev.count >= 2)) { Input.markButton(ev.id); special = true; }
  }
  if (playback) {
    Input.dragX = Input.dragY = 0;
    if (playback->done() || playback->nextIsContinue()) { endPlayback(RunEnd::Quit); return; }
    simulateFlight(playback->nextFrame());
    if (state == ST_PLAY && playback && playback->done()) endPlayback(RunEnd::Quit);
  } else {
    FlightInput input = readFlight(special);
    if (recording) recording->record(input);
    simulateFlight(input);
  }
}

void renderWorld() {
  Game &g = *G;
  Player &p = g.p;
  // Snap the ship and its marker to the same world pixel before rotating the view.
  const int px = jr(p.x), py = jr(p.y);
  BG.draw(g.stage);
  bool frozen = g.freeze > 0;
  if (frozen) fillRect(0, 0, W, H, rgba(41, 173, 255, 0.09));
  for (auto &it : g.items) {
    const Spr &spr = it.type == IT_COIN ? SPR.coin : it.type == IT_POWER ? SPR.power : SPR.gems[it.g & 3];
    drawSpr(spr, it.x, it.y, false, it.type == IT_POWER ? 1 : 0.55);
  }
  for (auto &s : g.ps) drawSpr(*s.spr, s.x, s.y, false, 0.48);
  if (g.boss) g.boss->draw();
  for (auto &e : g.enemies) if (!e->isBoss) e->draw();
  if (!p.dead) {
    fillRect(px - 1, py + 6, 3, 2 + p.t % 3, PAL('9'));
    drawSpr(*g.ch->spr, px, py, false, p.inv > 0 && p.t % 12 < 6 ? 0.55 : 1);
  }
  if (g.shield > 0 && !p.dead) {
    pxRing(p.x, p.y, 24, PAL('e'), 1.5);
    pxRing(p.x, p.y, 22, withA(PAL('7'), g.shield < 30 ? 0.4 : 0.75), 3);
  }
  if (g.blinkFx.t > 0) {
    auto &f = g.blinkFx;
    for (int i = 0; i <= 14; i++)
      fillRect(jr(lerp(f.x0, f.x1, i / 14.0)), jr(lerp(f.y0, f.y1, i / 14.0)), 2, 2, withA(PAL('a'), f.t / 14.0));
  }
  for (auto &q : g.parts) fillRect(jr(q.x), jr(q.y), q.s, q.s, withA(PAL(q.c), 0.65));
  for (auto &r : g.rings) pxRing(r.x, r.y, r.r, withA(PAL(r.c), 0.55), 3);
  for (auto &b : g.eb) drawSpr(frozen ? *bulletSpr(BR(b.sz) ? b.sz : 's', '6') : *b.spr, b.x, b.y);
  if (state == ST_PLAY && p.focus && !p.dead) {
    pxCircle(px, py, Player::hitRadius + 1, PAL('0'));  // Contrast border, not damage area.
    pxCircle(px, py, Player::hitRadius, PAL('8'));
    fillRect(px, py, 1, 1, PAL('7'));
  }
}

void bar(int x, int y, int w, int h, double frac, Col col) {
  fillRect(x - 1, y - 1, w + 2, h + 2, PAL('0'));
  fillRect(x, y, w, h, PAL('1'));
  fillRect(x, y, jr(w * clampd(frac, 0, 1)), h, col);
}
void renderStageClear(const Game &g) {
  int SW = View.SW, y = View.SH / 2 - 18;
  fillRect(SW / 2 - 59, y - 6, 118, 40, rgba(0, 0, 0, 0.75));
  drawText(g.stage == STAGE_COUNT - 1 ? "ALL CLEAR!" : "STAGE CLEAR!", SW / 2.0, y, PAL('a'), {CENTER, 2});
  drawText("BONUS " + std::to_string(g.bossBonus), SW / 2.0, y + 15, PAL('b'), {CENTER});
  drawText("SCORE " + std::to_string(g.score), SW / 2.0, y + 24, PAL('7'), {CENTER});
}
void renderHUD() {
  const Game &g = *G;
  const Player &p = g.p;
  int SW = View.SW, SH = View.SH;
  bool touch = Input.usingTouch;
  int footer = SH - View.bottomRail;
  Col panel = hexc(0x111426), edge = hexc(0x29304b);
  fillRect(0, 0, SW, View.topRail, panel);
  fillRect(0, View.topRail - 1, SW, 1, edge);
  fillRect(0, footer, SW, View.bottomRail, panel);
  fillRect(0, footer, SW, 1, edge);

  char buf[32];
  std::snprintf(buf, sizeof buf, "%08lld", g.score);
  int scoreW = textW(buf);
  drawText(buf, 4, 2, PAL('7'));
  int lx = SW - (touch ? 20 : 4);
  drawText("@ X" + std::to_string(g.lives), lx, 2, PAL('8'), {RIGHT});
  if (touch) {
    Rect b = pauseBtn();
    fillRect(b.x + 4, 2, 2, 5, PAL('6')); fillRect(b.x + 9, 2, 2, 5, PAL('6'));
  }
  if (g.boss && !g.boss->dead) {
    const Boss &b = *g.boss;
    int bx = 12 + scoreW, bw = lx - bx - 29;
    bar(bx, 3, bw, 3, b.hp / b.maxhp, PAL('5'));
    int from = jr(bw * b.phaseHp(b.phase + 1) / b.maxhp), to = jr(bw * b.hp / b.maxhp);
    const char *colors = "cba8";
    if (to > from) fillRect(bx + from, 3, to - from, 3, PAL(b.damageable() ? colors[b.phase] : '6'));
    for (int i = 1; i < int(b.phases.size()); i++) fillRect(bx + jr(bw * b.phaseHp(i) / b.maxhp), 2, 1, 5, PAL('0'));
    drawText(b.name, 4, 10, PAL('e'));
    if (!b.entering && !b.dying)
      drawText(std::to_string(b.phase + 1) + "/" + std::to_string(b.phases.size()) + " " + b.phaseInfo().name,
               SW - 4, 10, PAL(colors[b.phase]), {RIGHT});
  } else {
    // Difficulty always shows; the HI beside it is hidden while a replay plays.
    const DifficultyDef &df = difficulty();
    string name = df.name, hi;
    if (!playback) { std::snprintf(buf, sizeof buf, " HI %08lld", Records.best(g.diff)); hi = buf; }
    int hx = jr(SW / 2.0 - textW(name + hi) / 2.0);
    drawText(name, hx, 2, PAL(df.col));
    if (!hi.empty()) drawText(hi, hx + textW(name) + 1, 2, PAL('6'));
    static const char *stageLabels[] = {"STAGE 1", "STAGE 2", "STAGE 3"};
    drawText(stageName(g.stage), 4, 10, PAL('6'));
    drawText(stageLabels[g.stage], SW - 4, 10, PAL('6'), {RIGHT});
  }
  if (state == ST_PLAY) {
    const Boss *b = g.boss.get();
    const int remaining = b && b->ptime >= 90 && !b->dying && b->segmentSpent() ? b->patternRemaining() : 0;
    if (toast.t > 0) drawText(toast.text, 4, 17, PAL('a'));
    else if (g.warnT > 0) drawText("WARNING: BOSS APPROACHING", 4, 17, PAL('e'));
    else if (remaining > 0) {
      drawText("SEGMENT DOWN - KEEP DODGING", 4, 17, PAL('a'));
      bar(SW - 44, 18, 40, 3, 1.0 - remaining / double(b->phaseInfo().patternLength), PAL('a'));
    } else if (g.clearT == 0 && g.tip.t > 0 && !bossDying()) drawText(g.tip.text, 4, 17, PAL('a'));
  }

  bool zap = isChar(g.ch, "zap");
  bool ready = p.meter >= (zap ? 33 : 100);
  bool active = g.shield > 0 || g.freeze > 0;
  Col col = PAL(g.ch->col);
  drawText(g.ch->sp, 4, footer + 6, ready || active ? col : PAL('6'));
  if (zap) {
    for (int i = 0; i < 3; i++)
      bar(44 + i * 17, footer + 6, 15, 4, (p.meter - i * 33) / 33, p.meter >= (i + 1) * 33 ? col : PAL('5'));
  } else {
    bar(44, footer + 6, 50, 4, p.meter / 100, ready ? col : PAL('5'));
  }
  drawText("PWR", 104, footer + 6, PAL('6'));
  for (int i = 0; i < 4; i++) fillRect(117 + i * 4, footer + 6, 3, 4, PAL(i < g.power ? 'a' : '5'));
  if (playback) {
    drawText("REPLAY", SW - 4, footer + 6, PAL('a'), {RIGHT});
  } else if (touch) {
    Rect b = spBtn();
    drawBox(b.x + 2, b.y + 2, b.w - 4, b.h - 4, PAL('1'), ready ? col : edge);
    drawText("SP", b.x + b.w / 2, b.y + 6, PAL(ready ? '7' : '6'), {CENTER});
  }
}

// ---------- Pause, continue, results and local records ----------
vector<string> pauseItems() {
  const char *o[3] = {"AUTO", "VERTICAL", "HORIZONTAL"};
  return {"RESUME", string("SOUND: ") + (Audio.muted() ? "OFF" : "ON"), string("SCREEN: ") + o[View.mode],
          string("FULLSCREEN: ") + (isFullscreen() ? "ON" : "OFF"), playback ? "STOP REPLAY" : "QUIT TO TITLE", "QUIT GAME"};
}
vector<Rect> pauseRects() { return menuRects(6, View.SH / 2 - 26, 15); }
void leaveFlight() { if (playback) openArcade(ST_REPLAYS); else quitToTitle(); }
void updatePause() {
  if (Input.pressed(A_PAUSE)) { setPause(false); return; }
  if (Input.pressed(A_QUIT)) { leaveFlight(); return; }
  updateMenu(pauseRects(), [](int i) {
    switch (i) {
      case 0: setPause(false); break;
      case 1: Audio.toggleMute(); break;
      case 2: cycleOrientation(); break;
      case 3: toggleFullscreen(); break;
      case 4: leaveFlight(); break;
      default: running = false;
    }
  });
}
void renderOverlay(const string &title, Col col, const vector<string> &lines, int top) {
  int SW = View.SW;
  fillRect(0, 0, SW, View.SH, rgba(0, 0, 0, 0.6));
  drawText(title, SW / 2.0, top, col, {CENTER, 2});
  for (size_t i = 0; i < lines.size(); i++) drawText(lines[i], SW / 2.0, top + 18 + int(i) * 8, PAL('7'), {CENTER});
}
vector<Rect> overRects() { return menuRects(2, View.SH / 2 + 4); }
void resumeCredit() {
  if (!continueStage()) return;
  if (recording) recording->recordContinue();
  Input.dragX = Input.dragY = 0;
  setState(ST_PLAY);
}
void updateOver() {
  if (playback) {
    if (Input.pressed(A_BACK)) { openArcade(ST_REPLAYS); return; }
    if (stateT >= 60) {
      playback->block++;
      resumeCredit();
    }
    return;
  }
  if (stateT < 30) return;
  if (Input.pressed(A_BACK)) { archiveRun(RunEnd::Over); setState(ST_RESULTS); return; }
  updateMenu(overRects(), [](int i) {
    if (i == 0) resumeCredit();
    else { archiveRun(RunEnd::Over); setState(ST_RESULTS); }
  });
}
vector<Rect> resultRects() { return menuRects(4, View.SH / 2 - 12); }
bool resultsReady() { return stateT >= (state == ST_WIN ? 60 : 30); }
void updateResults() {
  if (state == ST_WIN) {
    if (stateT % 8 == 0)
      for (int i = 0; i < 3; i++) G->parts.push_back({rnd(W), -4, rnd(-0.5, 0.5), rnd(1, 2.5), 200, pick({'e', 'a', 'c', 'b', '9'}), 2});
    for (auto &q : G->parts) { q.x += q.vx; q.y += q.vy; if (--q.life <= 0 || q.y > H) q.dead = true; }
    compact(G->parts);
    BG.update(1);
  }
  if (!resultsReady()) return;
  if (Input.pressed(A_BACK)) { quitToTitle(); return; }
  updateMenu(resultRects(), [](int i) {
    if (i == 0) startGame(G->ci);
    else if (i == 1) openArcade(ST_REPLAYS);
    else if (i == 2) openArcade(ST_SCORES);
    else quitToTitle();
  });
}
vector<Rect> replayRects() { return menuRects(int(Records.replays.size()) + 1, View.SH / 2 - 44, 17, std::min(View.SW - 12, 220)); }
vector<Rect> scoreRects() { return menuRects(1, View.SH / 2 + 57); }
std::array<Rect, DIFFICULTY_COUNT> scoreTabs() {
  constexpr int w = 38, gap = 2;
  int x = View.SW / 2 - (DIFFICULTY_COUNT * (w + gap) - gap) / 2, y = View.SH / 2 - 68;
  std::array<Rect, DIFFICULTY_COUNT> rects;
  for (auto &r : rects) { r = {x, y, w, 11}; x += w + gap; }
  return rects;
}
void updateRecords() {
  BG.update(1);
  if (Input.pressed(A_BACK)) { quitToTitle(); return; }
  if (state == ST_SCORES) {
    int step = Input.pressed(A_LEFT) ? -1 : Input.pressed(A_RIGHT) ? 1 : 0;
    if (step) { scoreDiff = (scoreDiff + step + DIFFICULTY_COUNT) % DIFFICULTY_COUNT; sfx("select"); return; }
    auto tabs = scoreTabs();
    for (auto &ev : Input.events)
      for (int d = 0; d < DIFFICULTY_COUNT; d++)
        if (ev.type == 1 && hit(tabs[d], ev.x, ev.y)) { scoreDiff = d; sfx("select"); return; }
    updateMenu(scoreRects(), [](int) { quitToTitle(); });
  }
  else updateMenu(replayRects(), [](int i) {
    if (i == int(Records.replays.size())) quitToTitle();
    else startReplay(Records.replays[size_t(i)]);
  });
}
string formatScore(long long score) {
  char buf[32]; std::snprintf(buf, sizeof buf, "%08lld", score);
  return buf;
}
void renderRecords() {
  int mid = View.SW / 2, top = View.SH / 2 - 82;
  fillRect(0, 0, View.SW, View.SH, rgba(0, 0, 0, 0.55));
  if (state == ST_REPLAYS) {
    drawText("REPLAYS", mid, top, PAL('e'), {CENTER, 2});
    drawText("LAST FIVE RUNS - SELECT TO WATCH", mid, top + 17, PAL('6'), {CENTER});
    vector<string> labels;
    for (auto &r : Records.replays) {
      string end = r.end == RunEnd::Clear ? "CLEAR" : "S" + std::to_string(r.stage + 1);
      if (r.end == RunEnd::Quit) end += " QUIT";
      labels.push_back(string(DIFFICULTIES[r.difficulty].name) + " " + CHARS[r.pilot].name + " @" + std::to_string(r.lives) + " " +
                       formatScore(r.score) + " " + end +
                       (r.continues ? " C" + std::to_string(r.continues) : ""));
    }
    labels.push_back("BACK");
    drawMenu(labels, replayRects());
    if (Records.replays.empty()) drawText("NO SAVED RUNS YET", mid, top + 62, PAL('6'), {CENTER});
  } else {
    drawText("HIGH SCORES", mid, top, PAL('a'), {CENTER, 2});
    auto tabs = scoreTabs();
    for (int d = 0; d < DIFFICULTY_COUNT; d++) {
      const Rect &r = tabs[d];
      bool on = d == scoreDiff;
      Col col = PAL(DIFFICULTIES[d].col);
      drawBox(r.x, r.y, r.w, r.h, on ? PAL('2') : rgba(29, 43, 83, 0.85), on ? col : PAL('5'));
      drawText(DIFFICULTIES[d].name, r.x + r.w / 2.0, r.y + 3, on ? col : PAL('6'), {CENTER});
    }
    const auto &table = Records.scores[scoreDiff];
    int x = mid - 79, y = top + 29;
    if (table.empty()) drawText("NO SCORES YET", mid, y, PAL('6'), {CENTER});
    for (size_t i = 0; i < table.size(); ++i, y += 10) {
      const auto &e = table[i];
      Col col = PAL(i == 0 ? 'a' : '7');
      drawText(std::to_string(i + 1), x + 8, y, col, {RIGHT});
      drawText(formatScore(e.score), x + 85, y, col, {RIGHT});
      drawText(e.pilot >= 0 ? CHARS[e.pilot].name : "LEGACY", x + 98, y, PAL('6'));
      if (e.pilot >= 0) drawText("@" + std::to_string(e.lives), x + 127, y, PAL('8'));
      if (e.stage >= 0) drawText(e.cleared ? "CLEAR" : "S" + std::to_string(e.stage + 1), x + 156, y, PAL('6'), {RIGHT});
    }
    drawText(Input.usingTouch ? "SINGLE CREDIT RUNS ONLY - TAP A TAB" : "SINGLE CREDIT RUNS ONLY - LEFT/RIGHT",
             mid, top + 131, PAL('6'), {CENTER});
    drawMenu({"BACK"}, scoreRects());
  }
}

// ---------- Music player ----------
struct MusicLayout {
  int mid = View.SW / 2, width = std::min(View.SW - 12, 248), top = (View.SH - 202) / 2;
  int left = mid - width / 2;
  Rect row(int slot) const { return {left + 4, top + 60 + slot * 12, width - 8, 11}; }
  Rect pagePrev() const { return {left + 4, top + 147, 28, 12}; }
  Rect pageNext() const { return {left + width - 32, top + 147, 28, 12}; }
  std::array<Rect, 5> controls() const {
    return {{{mid - 80, top + 165, 24, 14}, {mid - 54, top + 165, 34, 14},
             {mid - 18, top + 165, 24, 14}, {mid + 8, top + 165, 46, 14}, {mid + 56, top + 165, 24, 14}}};
  }
};

void updateMusicPlayer() {
  BG.update(1);
  Music.followTransport();
  if (Input.pressed(A_BACK)) { quitToTitle(); return; }
  if (Input.pressed(A_LEFT)) Music.changePage(-1);
  if (Input.pressed(A_RIGHT)) Music.changePage(1);
  if (Input.pressed(A_UP)) Music.selected = Music.wrap(Music.selected - 1);
  if (Input.pressed(A_DOWN)) Music.selected = Music.wrap(Music.selected + 1);
  if (Input.pressed(A_REPEAT)) Music.toggleRepeat();
  if (Input.pressed(A_PAUSE)) Music.togglePause();
  else if (Input.pressed(A_CONFIRM)) Music.activate(Music.selected);

  const MusicLayout layout;
  const auto controls = layout.controls();
  for (const auto &ev : Input.events) {
    if (ev.type != 1) continue;
    if (hit(controls[4], ev.x, ev.y)) { quitToTitle(); return; }
    if (hit(controls[0], ev.x, ev.y)) Music.play(Music.wrap(Music.playing - 1));
    else if (hit(controls[1], ev.x, ev.y)) Music.togglePause();
    else if (hit(controls[2], ev.x, ev.y)) Music.play(Music.wrap(Music.playing + 1));
    else if (hit(controls[3], ev.x, ev.y)) Music.toggleRepeat();
    else if (Music.pages() > 1 && hit(layout.pagePrev(), ev.x, ev.y)) Music.changePage(-1);
    else if (Music.pages() > 1 && hit(layout.pageNext(), ev.x, ev.y)) Music.changePage(1);
    else {
      int first = Music.page() * Music.pageSize;
      for (int slot = 0; slot < Music.pageSize && first + slot < Music.count(); ++slot) {
        if (hit(layout.row(slot), ev.x, ev.y)) { Music.activate(first + slot); break; }
      }
    }
  }
}

string fitMusicText(string text, int width) {
  if (textW(text) > width) { text.resize((width + 1) / 4 - 3); text += "..."; }
  return text;
}

string musicTime(int seconds) {
  char time[24];
  std::snprintf(time, sizeof time, "%d:%02d", seconds / 60, seconds % 60);
  return time;
}

// ---------- Settings ----------
// Lives and soundtrack persist in settings.txt; a new lives count applies from the next run.
enum SettingItem { SET_LIVES, SET_SOUNDTRACK, SET_BACK, SET_COUNT };
vector<Rect> settingsRects() { return menuRects(SET_COUNT, View.SH / 2 - 20, 17, std::min(View.SW - 12, 150)); }
void saveSettings() { if (!Records.saveSettings()) showToast("SETTINGS NOT SAVED"); }
void adjustSetting(int item, int step) {
  Settings &s = Records.settings;
  if (item == SET_LIVES) {
    constexpr int range = MAX_LIVES - MIN_LIVES + 1;
    s.lives = MIN_LIVES + (s.lives - MIN_LIVES + step + range) % range;
  } else {
    constexpr int n = std::size(soundtracks);
    int i = int(std::find(std::begin(soundtracks), std::end(soundtracks), &soundtrack()) - std::begin(soundtracks));
    setSoundtrack(soundtracks[(i + step + n) % n]);
    s.soundtrack = soundtrack().id;
    Audio.play(soundtrack().title, Quantize::Beat);
  }
  sfx("select");
  saveSettings();
}
void leaveSettings() { sfx("confirm"); quitToTitle(); }
void updateSettings() {
  BG.update(1);
  if (Input.pressed(A_BACK)) { quitToTitle(); return; }
  bool value = menuSel != SET_BACK;
  if (Input.pressed(A_UP)) { menuSel = (menuSel + SET_COUNT - 1) % SET_COUNT; sfx("select"); }
  else if (Input.pressed(A_DOWN)) { menuSel = (menuSel + 1) % SET_COUNT; sfx("select"); }
  else if (value && Input.pressed(A_LEFT)) adjustSetting(menuSel, -1);
  else if (value && Input.pressed(A_RIGHT)) adjustSetting(menuSel, 1);
  if (Input.pressed(A_CONFIRM)) {
    if (value) adjustSetting(menuSel, 1);
    else { leaveSettings(); return; }
  }
  auto rects = settingsRects();
  for (auto &ev : Input.events) {
    if (ev.type != 1) continue;
    for (int i = 0; i < SET_COUNT; i++) {
      const Rect &r = rects[size_t(i)];
      if (!hit(r, ev.x, ev.y)) continue;
      menuSel = i;
      if (i == SET_BACK) { leaveSettings(); return; }
      adjustSetting(i, ev.x < r.x + r.w / 2 ? -1 : 1);
      return;
    }
  }
}
void renderSettings() {
  int mid = View.SW / 2, top = View.SH / 2 - 60;
  fillRect(0, 0, View.SW, View.SH, rgba(0, 0, 0, 0.55));
  drawText("SETTINGS", mid, top, PAL('a'), {CENTER, 2});
  drawText("LIVES APPLY TO THE NEXT RUN", mid, top + 17, PAL('6'), {CENTER});
  auto rects = settingsRects();
  const char *names[SET_COUNT] = {"LIVES", "SOUNDTRACK", "BACK"};
  for (int i = 0; i < SET_COUNT; i++) {
    const Rect &r = rects[size_t(i)];
    bool on = i == menuSel;
    Col col = PAL(on ? '7' : '6');
    drawBox(r.x, r.y, r.w, r.h, on ? PAL('2') : rgba(29, 43, 83, 0.85), PAL(on ? 'e' : '5'));
    if (i == SET_BACK) { drawText(on ? "> BACK <" : "BACK", r.x + r.w / 2.0, r.y + 4, col, {CENTER}); continue; }
    drawText(names[i], r.x + 5, r.y + 4, col);
    int room = r.w - 10 - textW(names[i]) - 6 - textW("<  >");
    string v = i == SET_LIVES ? std::to_string(Records.settings.lives) : fitMusicText(soundtrack().name, room);
    drawText("< " + v + " >", r.x + r.w - 5, r.y + 4, i == SET_LIVES ? PAL('8') : col, {RIGHT});
  }
  drawText(Input.usingTouch ? "TAP A SIDE OF A ROW TO CHANGE IT" : "UP/DOWN PICK - LEFT/RIGHT CHANGE", mid, top + 96, PAL('6'), {CENTER});
}

void renderMusicPlayer() {
  const MusicLayout layout;
  const int x = layout.left, y = layout.top, w = layout.width, mid = layout.mid;
  const auto t = Audio.transport();
  const Cue &cue = *Music.tracks[Music.playing];
  const double progress = t.cue == &cue ? t.loopProgress : 0;
  const double duration = 15.0 * cue.steps.size() / cue.bpm;
  auto button = [](const Rect &r, const char *label, bool accent = false) {
    drawBox(r.x, r.y, r.w, r.h, PAL(accent ? '2' : '1'), PAL(accent ? 'a' : '5'));
    drawText(label, r.x + r.w / 2, r.y + (r.h - 5) / 2, PAL(accent ? 'a' : '7'), {CENTER});
  };
  fillRect(0, 0, View.SW, View.SH, rgba(0, 0, 0, 0.53));
  drawBox(x, y, w, 202, rgba(17, 23, 53, 0.94), PAL('5'));
  drawText("MUSIC PLAYER", mid, y + 6, PAL('e'), {CENTER, 2});
  const string heading = string(Music.pack->name) + " SOUNDTRACK - " + std::to_string(Music.count()) + " TRACKS";
  drawText(fitMusicText(heading, w - 12), mid, y + 21, PAL('6'), {CENTER});
  drawText(fitMusicText(cue.title, w - 12), mid, y + 34, PAL('a'), {CENTER});
  fillRect(x + 5, y + 43, w - 10, 3, PAL('5'));
  const int filled = int((w - 10) * progress);
  if (filled) fillRect(x + 5, y + 43, filled, 3, PAL('a'));
  const char *status = !t.cue && !t.pending ? "AUDIO UNAVAILABLE" : Music.paused ? "PAUSED" : Audio.muted() ? "MUTED" : "PLAYING";
  drawText(status, x + 5, y + 49, PAL('6'));
  drawText(musicTime(int(duration * progress)) + " / " + musicTime(int(duration)), x + w - 5, y + 49, PAL('6'), {RIGHT});

  const int first = Music.page() * Music.pageSize;
  for (int slot = 0; slot < Music.pageSize && first + slot < Music.count(); ++slot) {
    const int index = first + slot;
    const auto r = layout.row(slot);
    const bool selected = Music.selected == index, playing = Music.playing == index;
    drawBox(r.x, r.y, r.w, r.h, PAL(selected ? '2' : '1'), PAL(selected ? 'e' : '5'));
    drawText(playing ? ">" : "", r.x + 3, r.y + 3, PAL('a'));
    drawText(std::to_string(index + 1), r.x + 17, r.y + 3, PAL('6'), {RIGHT});
    drawText(fitMusicText(Music.tracks[index]->title, r.w - 26), r.x + 22, r.y + 3, PAL(playing ? 'a' : '7'));
  }
  if (Music.pages() > 1) {
    button(layout.pagePrev(), "<");
    button(layout.pageNext(), ">");
    drawText("PAGE " + std::to_string(Music.page() + 1) + " / " + std::to_string(Music.pages()), mid, y + 151, PAL('6'), {CENTER});
  }
  const auto controls = layout.controls();
  button(controls[0], "PREV");
  button(controls[1], Music.paused ? "RESUME" : "PAUSE", true);
  button(controls[2], "NEXT");
  button(controls[3], Music.repeatOne ? "REPEAT ONE" : "REPEAT ALL", Music.repeatOne);
  button(controls[4], "BACK");
  if (Input.usingTouch) {
    drawText("TAP A TRACK TO PLAY", mid, y + 188, PAL('6'), {CENTER});
  } else {
    drawText("UP/DOWN TRACK   LEFT/RIGHT PAGE", mid, y + 183, PAL('6'), {CENTER});
    drawText("ENTER PLAY   P PAUSE   R REPEAT", mid, y + 192, PAL('6'), {CENTER});
  }
}
void renderResults() {
  string status;
  if (practiceMode()) status = "PRACTICE - UNRANKED";
  else if (G->continues) status = "CONTINUES USED " + std::to_string(G->continues) + " - UNRANKED";
  else if (lastRank > 0) status = "HIGH SCORE RANK " + std::to_string(lastRank);
  else status = "SINGLE CREDIT RUN";
  renderOverlay(state == ST_WIN ? "YOU WIN!" : "GAME OVER", PAL(state == ST_WIN ? 'a' : '8'),
                {string("DIFFICULTY ") + difficulty().name + " - LIVES " + std::to_string(G->reserves), "SCORE " + formatScore(G->score),
                 "HI " + formatScore(Records.best(G->diff)), status},
                View.SH / 2 - 65);
  if (resultsReady()) drawMenu({"RETRY", "REPLAYS", "HIGH SCORES", "TITLE"}, resultRects());
}

// ---------- Frame ----------
void update() {
  Input.pollPad();
  if (Input.pressed(A_MUTE)) Audio.toggleMute();
  stateT++;
  if (toast.t > 0) toast.t--;
  switch (state) {
    case ST_TITLE: updateTitle(); break;
    case ST_PLAY: updatePlay(); break;
    case ST_PAUSE: updatePause(); break;
    case ST_OVER: updateOver(); break;
    case ST_WIN: case ST_RESULTS: updateResults(); break;
    case ST_SCORES: case ST_REPLAYS: updateRecords(); break;
    case ST_MUSIC: updateMusicPlayer(); break;
    case ST_SETTINGS: updateSettings(); break;
  }
  Input.endStep();
}
void render() {
  // 1) world (always 180x320, forward = up)
  SDL_SetRenderTarget(R, View.worldTex);
  SDL_SetRenderDrawColor(R, 0, 0, 0, 255);
  SDL_RenderClear(R);
  if (!G) BG.draw(0); else renderWorld();
  // 2) screen: world rotated for landscape + HUD/UI
  SDL_SetRenderTarget(R, View.screenTex);
  SDL_SetRenderDrawColor(R, 0, 0, 0, 255);
  SDL_RenderClear(R);
  double sh = G && state == ST_PLAY ? std::min(G->shake * 0.25, 2.0) : 0;
  int sx = G && sh > 0 ? jr(std::sin(G->t * 2.1) * sh) : 0;
  int sy = G && sh > 0 ? jr(std::cos(G->t * 1.7) * sh) : 0;
  int worldTop = !G ? View.railHeight / 2 : View.topRail;
  SDL_Rect wd{(View.SW - W) / 2 + sx, worldTop + ((View.land ? W : H) - H) / 2 + sy, W, H};
  SDL_RenderCopyEx(R, View.worldTex, nullptr, &wd, View.land ? 90 : 0, nullptr, SDL_FLIP_NONE);
  if (!G) {
    if (state == ST_TITLE) renderTitleScreen();
    else if (state == ST_MUSIC) renderMusicPlayer();
    else if (state == ST_SETTINGS) renderSettings();
    else renderRecords();
  } else {
    for (auto &t : G->texts) {
      double tx, ty; View.w2s(t.x, t.y, tx, ty);
      double margin = textW(t.s) / 2.0 + 2;
      drawText(t.s, clampd(tx + sx, margin, View.SW - margin), ty + sy, PAL(t.col), {CENTER});
    }
    renderHUD();
    if (state == ST_PLAY && G->clearT > 0) renderStageClear(*G);
    if (state == ST_PAUSE) {
      renderOverlay("PAUSED", PAL('a'), {Input.usingTouch ? "" : "P/ESC RESUME - M MUTE"}, View.SH / 2 - 60);
      drawMenu(pauseItems(), pauseRects());
    } else if (state == ST_OVER) {
      if (playback) {
        renderOverlay("GAME OVER", PAL('8'), {"REPLAY: RESTARTING STAGE"}, View.SH / 2 - 54);
      } else {
        string left = std::to_string(CONTINUE_LIMIT - G->continues);
        renderOverlay("CONTINUE?", PAL('a'), {"SCORE " + formatScore(G->score), "RESTART STAGE " + std::to_string(G->stage + 1),
                                              "SCORE RETURNS TO STAGE START", "CONTINUED RUNS ARE UNRANKED"}, View.SH / 2 - 59);
        if (stateT >= 30) drawMenu({"CONTINUE (" + left + ")", "FINISH RUN"}, overRects());
      }
    } else if (state == ST_WIN || state == ST_RESULTS) {
      renderResults();
    }
  }
  if (toast.t > 0 && state != ST_PLAY) {
    int w = textW(toast.text) + 8;
    fillRect(View.SW / 2 - w / 2, View.SH - 40, w, 11, rgba(0, 0, 0, 0.75));
    drawText(toast.text, View.SW / 2.0, View.SH - 37, PAL('a'), {CENTER});
  }
  // 3) window: letterbox + scaled screen
  SDL_SetRenderTarget(R, nullptr);
  SDL_SetRenderDrawColor(R, 11, 15, 31, 255);
  SDL_RenderClear(R);
  SDL_Rect d = View.dst;
  fillRect(d.x - 4, d.y - 4, d.w + 8, d.h + 8, PAL('1'));
  fillRect(d.x - 2, d.y - 2, d.w + 4, d.h + 4, PAL('0'));
  SDL_RenderCopy(R, View.screenTex, nullptr, &d);
}

bool saveScreenshot(const string &path) {
  int w = View.outW, h = View.outH;
  SDL_Surface *s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888);
  if (!s) return false;
  bool ok = SDL_RenderReadPixels(R, nullptr, SDL_PIXELFORMAT_ARGB8888, s->pixels, s->pitch) == 0 && SDL_SaveBMP(s, path.c_str()) == 0;
  SDL_FreeSurface(s);
  return ok;
}

// Headless balance/regression run: --sim N --auto [--god] [--char C] [--stage S] [--boss]
int runSim() {
  if (DBG.ch < 0) DBG.ch = 0;
  startGame(DBG.ch);
  int lastStage = -1, lastPhase = -1, deaths = 0;
  Boss *lastBoss = nullptr;
  for (long i = 0; i < DBG.sim; i++) {
    update();
    if (i % 120 == 0) render();
    if (state == ST_OVER || state == ST_RESULTS) { std::printf("OVER@%lds stage%d\n", i / 60, G->stage + 1); break; }
    if (state == ST_WIN) { std::printf("WIN@%lds score %lld\n", i / 60, G->score); break; }
    if (G->p.dead == 69) deaths++;
    if (G->stage != lastStage) { lastStage = G->stage; std::printf("stage%d@%lds\n", G->stage + 1, i / 60); }
    if (G->boss && (G->boss.get() != lastBoss || G->boss->phase != lastPhase)) {
      lastBoss = G->boss.get(); lastPhase = G->boss->phase;
      std::printf("  %s phase%d@%lds\n", G->boss->name.c_str(), lastPhase + 1, i / 60);
    }
  }
  if (G && G->boss) std::printf("  boss hp %.0f/%.0f\n", G->boss->hp, G->boss->maxhp);
  std::printf("deaths %d, score %lld, state %d\n", deaths, G ? G->score : 0, int(state));
  return 0;
}

// Parses args, opens the window, builds assets. Returns -1 to continue into the main loop, else an exit code.
int setup(int argc, char **argv) {
  bool startVertical = false, startFull = false, startMusic = false, soundtrackArg = false;
  int sizeW = 0, sizeH = 0;
  for (int i = 1; i < argc; i++) {
    string a = argv[i];
    auto next = [&](long def) { return i + 1 < argc ? std::atol(argv[++i]) : def; };
    if (a == "--god") DBG.god = true;
    else if (a == "--auto") DBG.autoplay = true;
    else if (a == "--boss") DBG.boss = true;
    else if (a == "--stage") DBG.stage = std::clamp(int(next(1)) - 1, 0, STAGE_COUNT - 1);
    else if (a == "--char") DBG.ch = std::clamp(int(next(0)), 0, 2);
    else if (a == "--speed") DBG.speed = std::max(1, int(next(1)));
    else if (a == "--sim") DBG.sim = next(0);
    else if (a == "--screenshot" && i + 2 < argc) { DBG.shot = argv[++i]; DBG.shotAt = std::atol(argv[++i]); }
    else if (a == "--vertical") { startVertical = true; View.mode = ORIENT_VERTICAL; }
    else if (a == "--horizontal") View.mode = ORIENT_HORIZONTAL;
    else if (a == "--fullscreen") startFull = true;
    else if (a == "--music") startMusic = true;
    else if (a == "--size" && i + 2 < argc) { sizeW = std::atoi(argv[++i]); sizeH = std::atoi(argv[++i]); }
    else if (a == "--difficulty") {
      string v = i + 1 < argc ? argv[++i] : "";
      for (auto &c : v) c = char(std::toupper((unsigned char)c));
      int found = -1;
      for (int d = 0; d < DIFFICULTY_COUNT; d++) if (v == DIFFICULTIES[d].name || v == std::to_string(d + 1)) found = d;
      if (found < 0) {
        std::fprintf(stderr, "Choose a difficulty:");
        for (const auto &d : DIFFICULTIES) std::fprintf(stderr, " %s", d.name);
        std::fputc('\n', stderr);
        return 1;
      }
      diffSel = found;
    } else if (a == "--soundtrack") {
      if (i + 1 == argc || !selectSoundtrack(argv[++i])) {
        std::fprintf(stderr, "Choose a soundtrack:");
        for (const auto *pack : soundtracks) std::fprintf(stderr, " %s (%s)", pack->id, pack->name);
        std::fputc('\n', stderr);
        return 1;
      }
      soundtrackArg = true;
    } else if (a == "--help" || a == "-h") {
      std::printf("STARPOP PANIC!\n  --fullscreen      start fullscreen (F11 / Alt+Enter toggles)\n"
                  "  --vertical        vertical (TATE) screen   --horizontal  horizontal screen\n"
                  "                    default: follows the window shape; F2 cycles in-game\n"
                  "  --soundtrack ID   play this soundtrack for the session (default: SETTINGS choice, else %s)\n"
                  "  --difficulty D    preselect EASY (default), NORMAL, HARD or PANIC\n"
                  "  --music           open the soundtrack player without starting a run\n", soundtracks[0]->id);
      return 0;
    }
  }
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
  SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER | SDL_INIT_EVENTS) != 0) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) { std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError()); return 1; }
  }
  int ww = startVertical ? W * 3 : H * 4, wh = View.screenHeight(!startVertical) * (startVertical ? 3 : 4);
  if (sizeW > 0 && sizeH > 0) { ww = sizeW; wh = sizeH; }
  win = SDL_CreateWindow("STARPOP PANIC!", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, ww, wh,
                         SDL_WINDOW_RESIZABLE | (startFull ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
  if (!win) { std::fprintf(stderr, "window failed: %s\n", SDL_GetError()); return 1; }
  SDL_SetWindowMinimumSize(win, W, W);
  bool headless = DBG.sim > 0 || !DBG.shot.empty();
  R = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE | (headless ? 0 : SDL_RENDERER_PRESENTVSYNC));
  if (!R) R = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_TARGETTEXTURE);
  if (!R) { std::fprintf(stderr, "renderer failed: %s\n", SDL_GetError()); return 1; }
  SDL_SetRenderDrawBlendMode(R, SDL_BLENDMODE_BLEND);
  if (!startVertical && !startFull && !headless && sizeW <= 0) fitWindow();
  View.layout(win);
  buildFont();
  buildSprites();
  {  // window icon: NOVA's ship, 4x
    const Canvas &c = SPR.nova.cpu;
    const int s = 4;
    if (SDL_Surface *ic = SDL_CreateRGBSurfaceWithFormat(0, c.w * s, c.h * s, 32, SDL_PIXELFORMAT_RGBA32)) {
      for (int y = 0; y < c.h * s; y++)
        for (int x = 0; x < c.w * s; x++)
          ((Col *)((uint8_t *)ic->pixels + y * ic->pitch))[x] = c.px[size_t((y / s) * c.w + x / s)];
      SDL_SetWindowIcon(win, ic);
      SDL_FreeSurface(ic);
    }
  }
  BG.build();
  Records.load();
  if (!soundtrackArg && !Records.settings.soundtrack.empty()) selectSoundtrack(Records.settings.soundtrack);
  Audio.setMixProfile(soundtrack().mix);
  if (!headless) Audio.init();
  for (int i = 0; i < SDL_NumJoysticks(); i++)
    if (SDL_IsGameController(i) && !Input.pad) Input.pad = SDL_GameControllerOpen(i);
  setState(ST_TITLE);
  if (DBG.sim > 0) return runSim();
  if (startMusic) openArcade(ST_MUSIC);
  else if (DBG.ch >= 0) startGame(DBG.ch);
  if (!DBG.shot.empty()) {  // deterministic capture: simulate N frames, render once, save BMP
    for (long k = 0; k < DBG.shotAt; k++) update();
    render();
    bool ok = saveScreenshot(DBG.shot);
    std::printf(ok ? "saved %s\n" : "screenshot failed %s\n", DBG.shot.c_str());
    return ok ? 0 : 1;
  }
  return -1;
}
void pumpEvents() {
  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_QUIT) running = false;
    else if (e.type == SDL_WINDOWEVENT) {
      if (e.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) View.layout(win);
      else if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) { Input.releaseAll(); setPause(true); }
    } else if (e.type == SDL_KEYDOWN && !e.key.repeat &&
               (e.key.keysym.scancode == SDL_SCANCODE_F11 || (e.key.keysym.scancode == SDL_SCANCODE_RETURN && (e.key.keysym.mod & KMOD_ALT)))) {
      toggleFullscreen();
      continue;
    } else if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.scancode == SDL_SCANCODE_F2) {
      cycleOrientation();
      continue;
    }
    Input.handle(e);
  }
}

#ifndef STARPOP_NO_MAIN
int main(int argc, char **argv) {
  int rc = setup(argc, argv);
  if (rc >= 0) { Audio.shutdown(); SDL_Quit(); return rc; }
  SDL_RendererInfo info;
  SDL_GetRendererInfo(R, &info);
  bool vsync = info.flags & SDL_RENDERER_PRESENTVSYNC;
  const double STEP = 1.0 / 60;
  uint64_t freq = SDL_GetPerformanceFrequency(), last = SDL_GetPerformanceCounter();
  double acc = 0;
  while (running) {
    pumpEvents();
    SDL_ShowCursor(state == ST_PLAY && !DBG.autoplay ? SDL_DISABLE : SDL_ENABLE);
    uint64_t now = SDL_GetPerformanceCounter();
    acc += std::min(0.25, double(now - last) / freq) * DBG.speed;
    last = now;
    int n = 0;
    while (acc >= STEP && n < 8 * DBG.speed) { update(); acc -= STEP; n++; }
    if (n >= 8 * DBG.speed) acc = 0;
    if (!running) break;
    render();
    SDL_RenderPresent(R);
    if (!vsync) SDL_Delay(4);
  }
  archiveRun(state == ST_OVER ? RunEnd::Over : RunEnd::Quit);
  Audio.shutdown();
  SDL_Quit();
  return 0;
}
#endif
