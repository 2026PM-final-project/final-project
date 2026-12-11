#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <GL/gl.h>
#include "game.hpp"
#include "scores.hpp"
#include "viewport.hpp"
#include <optional>
#include <string>
#include <vector>

namespace bomber {
struct View {
    bool menu = true, help = false, paths = false, muted = false, ranking = false;
    float readyTime = 0.f;
    int scene = -1;
    float time = 0;
    std::vector<RankEntry> ranks;
    std::optional<RankEntry> latestClear;
    int latestClearRank = -1;
    float clearHighlightStarted = 0.f;
};
class Renderer {
public:
    bool initialize(HWND window);
    bool draw(const Game& game, const View& view, const std::wstring& capturePath = {});
    void resize(int width, int height);
    bool screenshot(const std::wstring& path, bool backBuffer = false);
    void shutdown();
private:
    HDC dc = nullptr;
    HGLRC context = nullptr;
    static constexpr int FontCount=5,ItemCountFont=4;
    GLuint fonts[FontCount]{}, retroTextures[12]{};
    std::array<std::array<int, 128>, FontCount> fontWidths{};
    float itemCountBaselineOffset=0.f;
    int width = CanvasWidth, height = CanvasHeight;
    Viewport viewport{0, 0, CanvasWidth, CanvasHeight};
    bool createFonts();
    bool initRetro();
    void retroBoard(const Game& game, const View& view);
    void retroHud(const Game& game, const View& view);
    void retroOverlay(const Game& game, const View& view);
    void retroTitleScreen();
    void centered(float x, float y, const std::string& str, int font,
                  float r, float g, float b);
    void ui();
    void text(float x, float y, const std::string& str, int font = 0,
              float r = .87f, float g = .91f, float b = .94f);
};
} // namespace bomber
