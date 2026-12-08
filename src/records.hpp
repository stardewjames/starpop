// Local arcade records. Replays store world-space inputs, not render or menu events.
#pragma once
#include "game.hpp"
#include <fstream>
#include <iomanip>
#include <limits>
#include <optional>
#include <sstream>

constexpr int SCORE_LIMIT = 10, REPLAY_LIMIT = 5;
constexpr int REPLAY_TICK_LIMIT = 2 * 60 * 60 * 60;
// Bump when changes to the rules alter how a recorded input stream plays back.
constexpr int REPLAY_VERSION = 3;
enum class RunEnd { Quit, Over, Clear };

struct ScoreEntry {
  long long score = 0;
  int pilot = -1, stage = -1, difficulty = 0, lives = DEFAULT_LIVES;
  bool cleared = false;
};
struct ReplayInfo {
  long long order = 0, score = 0;
  uint32_t seed = 0;
  int slot = -1, pilot = 0, stage = 0, difficulty = 0, lives = DEFAULT_LIVES, continues = 0, ticks = 0, blocks = 0;
  RunEnd end = RunEnd::Quit;
};
// Player preferences kept beside the records; an empty soundtrack id means the default pack.
struct Settings {
  int lives = DEFAULT_LIVES;
  string soundtrack;
};
struct ReplayBlock {
  FlightInput input;
  int ticks;  // A zero-length block is a stage continue, not a simulation tick.
};
struct ReplayData {
  ReplayInfo info;
  vector<ReplayBlock> steps;

  void record(const FlightInput &input) {
    if (info.ticks > REPLAY_TICK_LIMIT) return;
    if (++info.ticks > REPLAY_TICK_LIMIT) { steps.clear(); return; }
    if (!steps.empty() && steps.back().ticks && steps.back().input == input) steps.back().ticks++;
    else steps.push_back({input, 1});
  }
  void recordContinue() { if (info.ticks <= REPLAY_TICK_LIMIT) steps.push_back({{}, 0}); }
};
struct Playhead {
  ReplayData data;
  size_t block = 0;
  int elapsed = 0;
  bool done() const { return block == data.steps.size(); }
  bool nextIsContinue() const { return !done() && data.steps[block].ticks == 0; }
  FlightInput nextFrame() {
    const ReplayBlock &step = data.steps[block];
    if (++elapsed == step.ticks) { block++; elapsed = 0; }
    return step.input;
  }
};

struct ArcadeRecords {
  string directory;
  std::array<vector<ScoreEntry>, DIFFICULTY_COUNT> scores;  // Per difficulty, best first.
  vector<ReplayInfo> replays;  // Newest first; each file occupies one of five slots.
  Settings settings;

  void load() {
    char *pref = SDL_GetPrefPath("starpop", "starpop-panic");
    directory = pref ? pref : "";
    SDL_free(pref);
    for (auto &table : scores) table.clear();
    replays.clear();
    settings = {};
    if (directory.empty()) return;
    loadSettings();
    loadScores();
    for (int slot = 0; slot < REPLAY_LIMIT; ++slot) {
      std::ifstream in(replayPath(slot));
      if (auto info = readHeader(in, slot)) replays.push_back(*info);
    }
    sortReplays();
  }
  long long best(int difficulty) const { return scores[difficulty].empty() ? 0 : scores[difficulty].front().score; }

  // Positive is the saved rank; 0 did not place, -1 could not write.
  int submit(ScoreEntry entry) {
    if (entry.score <= 0) return 0;
    const auto &table = scores[entry.difficulty];
    auto at = std::find_if(table.begin(), table.end(), [&](const auto &e) { return e.score < entry.score; });
    size_t index = size_t(at - table.begin());
    if (index >= SCORE_LIMIT) return 0;
    vector<ScoreEntry> updated;
    updated.reserve(std::min(table.size() + 1, size_t(SCORE_LIMIT)));
    updated.insert(updated.end(), table.begin(), at);
    updated.push_back(entry);
    updated.insert(updated.end(), at, table.begin() + std::min(table.size(), size_t(SCORE_LIMIT - 1)));
    size_t total = 0;
    for (int d = 0; d < DIFFICULTY_COUNT; ++d) total += d == entry.difficulty ? updated.size() : scores[d].size();
    if (directory.empty() || !replace(directory + "arcade-scores.txt", [&](std::ostream &out) {
      out << "STARPOP_SCORES 2 " << total << '\n';
      for (int d = 0; d < DIFFICULTY_COUNT; ++d)
        for (auto &e : d == entry.difficulty ? updated : scores[d])
          out << e.score << ' ' << e.pilot << ' ' << e.stage << ' ' << e.cleared << ' ' << e.difficulty << ' ' << e.lives << '\n';
    })) return -1;
    scores[entry.difficulty] = std::move(updated);
    return int(index) + 1;
  }

  bool saveReplay(const ReplayData &run) {
    if (directory.empty() || run.info.ticks > REPLAY_TICK_LIMIT || run.steps.empty()) return false;
    if (!replays.empty() && replays.front().order == std::numeric_limits<long long>::max()) return false;
    ReplayInfo info = run.info;
    info.order = replays.empty() ? 1 : replays.front().order + 1;
    info.blocks = int(run.steps.size());
    info.slot = replays.size() == REPLAY_LIMIT ? replays.back().slot : 0;
    if (replays.size() < REPLAY_LIMIT)
      while (std::any_of(replays.begin(), replays.end(), [&](const auto &e) { return e.slot == info.slot; })) info.slot++;
    if (!replace(replayPath(info.slot), [&](std::ostream &out) {
      out << "STARPOP_REPLAY " << REPLAY_VERSION << '\n' << info.order << ' ' << info.seed << ' ' << info.pilot << ' '
          << info.stage << ' ' << info.score << ' ' << info.continues << ' ' << int(info.end) << ' ' << info.ticks << ' '
          << info.blocks << ' ' << info.difficulty << ' ' << info.lives << '\n';
      out << std::setprecision(std::numeric_limits<double>::max_digits10);
      for (const auto &step : run.steps) {
        out << step.ticks;
        if (step.ticks) out << ' ' << step.input.x << ' ' << step.input.y << ' ' << step.input.focus << ' ' << step.input.special;
        out << '\n';
      }
    })) return false;
    if (replays.size() == REPLAY_LIMIT) replays.pop_back();
    replays.insert(replays.begin(), info);
    return true;
  }
  bool saveSettings() const {
    return !directory.empty() && replace(directory + "settings.txt", [&](std::ostream &out) {
      out << "STARPOP_SETTINGS 1\n" << settings.lives << ' ' << (settings.soundtrack.empty() ? "-" : settings.soundtrack) << '\n';
    });
  }

  std::optional<ReplayData> openReplay(const ReplayInfo &selected) const {
    std::ifstream in(replayPath(selected.slot));
    auto info = readHeader(in, selected.slot);
    if (!info || info->order != selected.order) return {};
    ReplayData replay{*info, {}};
    replay.steps.reserve(info->blocks);
    int ticks = 0, continues = 0;
    for (int i = 0; i < info->blocks; ++i) {
      ReplayBlock step{};
      if (!(in >> step.ticks) || step.ticks < 0 || step.ticks > info->ticks - ticks) return {};
      if (step.ticks) {
        auto &f = step.input;
        if (!(in >> f.x >> f.y >> f.focus >> f.special) || !std::isfinite(f.x) || !std::isfinite(f.y)) return {};
        ticks += step.ticks;
      } else {
        if (!ticks || ++continues > info->continues) return {};
      }
      replay.steps.push_back(step);
    }
    if (ticks != info->ticks || continues != info->continues || !(in >> std::ws).eof()) return {};
    return replay;
  }

private:
  template <class F> static bool replace(const string &path, F write) {
    string tmp = path + "." + std::to_string(SDL_GetPerformanceCounter()) + ".tmp";
    std::ofstream out(tmp, std::ios::trunc);
    if (!out) return false;
    write(out);
    out.close();
    if (out && std::rename(tmp.c_str(), path.c_str()) == 0) return true;
    std::remove(tmp.c_str());
    return false;
  }
  // Keep prior rule versions' replay files intact when new runs use these slots.
  string replayPath(int slot) const {
    return directory + "replay-v" + std::to_string(REPLAY_VERSION) + "-" + std::to_string(slot + 1) + ".txt";
  }
  static bool pilotValid(int i) { return i >= 0 && i < int(std::size(CHARS)); }
  static bool stageValid(int i) { return i >= 0 && i < STAGE_COUNT; }
  static bool difficultyValid(int i) { return i >= 0 && i < DIFFICULTY_COUNT; }
  static bool livesValid(int i) { return i >= MIN_LIVES && i <= MAX_LIVES; }
  static std::optional<ReplayInfo> readHeader(std::istream &in, int slot) {
    ReplayInfo info;
    string magic, line;
    int version, end;
    if (!(in >> std::setw(32) >> magic >> version) || magic != "STARPOP_REPLAY" || version != REPLAY_VERSION) return {};
    if (!std::getline(in >> std::ws, line)) return {};
    std::istringstream fields(line);
    if (!(fields >> info.order >> info.seed >> info.pilot >> info.stage >> info.score >> info.continues >> end >> info.ticks >> info.blocks)) return {};
    // Replays saved before difficulties and the lives setting end here: EASY with the default lives.
    if (!(fields >> std::ws).eof() && !(fields >> info.difficulty >> info.lives)) return {};
    if (!(fields >> std::ws).eof()) return {};
    if (info.order <= 0 || !pilotValid(info.pilot) || !stageValid(info.stage) || !difficultyValid(info.difficulty) ||
        !livesValid(info.lives) || info.score < 0 ||
        info.continues < 0 || info.continues > CONTINUE_LIMIT || end < int(RunEnd::Quit) || end > int(RunEnd::Clear) ||
        info.ticks < 1 || info.ticks > REPLAY_TICK_LIMIT || info.blocks < 1 || info.blocks > info.ticks + info.continues) return {};
    info.slot = slot;
    info.end = RunEnd(end);
    return info;
  }
  void sortReplays() {
    std::sort(replays.begin(), replays.end(), [](const auto &a, const auto &b) { return a.order > b.order; });
  }
  // Version 1 files predate difficulties and the lives setting: EASY with the default lives.
  void loadScores() {
    std::ifstream in(directory + "arcade-scores.txt");
    string magic;
    int version, n;
    if ((in >> std::setw(32) >> magic >> version >> n) && magic == "STARPOP_SCORES" && (version == 1 || version == 2) && n >= 0 &&
        n <= SCORE_LIMIT * (version == 1 ? 1 : DIFFICULTY_COUNT)) {
      for (int i = 0; i < n; ++i) {
        ScoreEntry e;
        if (!(in >> e.score >> e.pilot >> e.stage >> e.cleared)) break;
        if (version == 2 && !(in >> e.difficulty >> e.lives)) break;
        if (e.score > 0 && difficultyValid(e.difficulty) && livesValid(e.lives) &&
            ((pilotValid(e.pilot) && stageValid(e.stage)) || (e.pilot == -1 && e.stage == -1)))
          scores[e.difficulty].push_back(e);
      }
      for (auto &table : scores) {
        std::stable_sort(table.begin(), table.end(), [](const auto &a, const auto &b) { return a.score > b.score; });
        if (table.size() > SCORE_LIMIT) table.resize(SCORE_LIMIT);
      }
    } else {
      std::ifstream legacy(directory + "hiscore.txt");
      long long score;
      if ((legacy >> score) && score > 0) scores[0].push_back({score, -1, -1, 0, DEFAULT_LIVES, false});
    }
  }
  void loadSettings() {
    std::ifstream in(directory + "settings.txt");
    string magic, soundtrack;
    int version, lives;
    if (!(in >> std::setw(32) >> magic >> version >> lives >> std::setw(64) >> soundtrack) || magic != "STARPOP_SETTINGS" ||
        version != 1 || !livesValid(lives)) return;
    settings.lives = lives;
    if (soundtrack != "-") settings.soundtrack = soundtrack;
  }
};
