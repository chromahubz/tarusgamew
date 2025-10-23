#pragma once

#include <string>
#include <SDL2/SDL.h>

namespace OsmosEngine {

struct WindowConfig {
    std::string title = "TARUS";
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    bool vsync = true;
    bool resizable = true;
};

class Window {
public:
    Window(const WindowConfig& config);
    ~Window();

    // Prevent copying
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool Initialize();
    void Shutdown();

    void PollEvents();
    bool ShouldClose() const { return m_ShouldClose; }

    // Getters
    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }
    float GetAspectRatio() const { return static_cast<float>(m_Width) / m_Height; }
    SDL_Window* GetNativeWindow() const { return m_Window; }

    // Check if window has focus
    bool HasFocus() const { return m_HasFocus; }

    // Set window title (useful for showing FPS)
    void SetTitle(const std::string& title);

private:
    void HandleEvent(const SDL_Event& event);

    WindowConfig m_Config;
    SDL_Window* m_Window;

    int m_Width;
    int m_Height;
    bool m_ShouldClose;
    bool m_HasFocus;
};

} // namespace OsmosEngine
