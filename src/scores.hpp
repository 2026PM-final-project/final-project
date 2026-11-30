#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace bomber {
// [01] Small local ranking model, shared by UI and persistence tests.
struct RankEntry { int score = 0, stage = 3, players = 1; std::string clearedAt; };
std::vector<RankEntry> readScores(const std::filesystem::path& path);
// newRankIndex is zero-based, or -1 if the new entry is not saved in the top ten.
bool saveScore(const std::filesystem::path& path, RankEntry entry, int* newRankIndex = nullptr);
std::string localTimestamp();
} // namespace bomber
