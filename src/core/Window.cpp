#include "Window.h"
#include <iostream>

namespace OsmosEngine {  // Keeping namespace for now, can refactor later

Window::Window(const WindowConfig& config)
    : m_Config(config)
    , m_Window(nullptr)
    , m_Width(config.width)
    , m_Height(config.height)
    , m_ShouldClose(false)
    , m_HasFocus(true)
{
}

Window::~Window() {
    Shutdown();
}

bool Window::Initialize() {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        std::cerr << "Failed to initialize SDL: " << SDL_GetError() << std::endl;
        return false;
    }

    // Set SDL to not create an OpenGL context (we'll use DirectX)
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "direct3d11");

    // Create window flags
    Uint32 flags = SDL_WINDOW_SHOWN;
    if (m_Config.fullscreen) {
        flags |= SDL_WINDOW_FULLSCREEN;
    }
    if (m_Config.resizable) {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    // Create window
    m_Window = SDL_CreateWindow(
        m_Config.title.c_str(),
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        m_Width,
        m_Height,
        flags
    );

    if (!m_Window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    std::cout << "Window created successfully: " << m_Width << "x" << m_Height << std::endl;
    return true;
}

void Window::Shutdown() {
    if (m_Window) {
        SDL_DestroyWindow(m_Window);
        m_Window = nullptr;
    }
    SDL_Quit();
}

void Window::PollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        HandleEvent(event);
    }
}

void Window::HandleEvent(const SDL_Event& event) {
    switch (event.type) {
        case SDL_QUIT:
            m_ShouldClose = true;
            break;

        case SDL_WINDOWEVENT:
            switch (event.window.event) {
                case SDL_WINDOWEVENT_RESIZED:
                case SDL_WINDOWEVENT_SIZE_CHANGED:
                    m_Width = event.window.data1;
                    m_Height = event.window.data2;
                    std::cout << "Window resized: " << m_Width << "x" << m_Height << std::endl;
                    break;

                case SDL_WINDOWEVENT_FOCUS_GAINED:
                    m_HasFocus = true;
                    break;

                case SDL_WINDOWEVENT_FOCUS_LOST:
                    m_HasFocus = false;
                    break;
            }
            break;

        case SDL_KEYDOWN:
            // ESC to close
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                m_ShouldClose = true;
            }
            break;
    }
}

void Window::SetTitle(const std::string& title) {
    if (m_Window) {
        SDL_SetWindowTitle(m_Window, title.c_str());
    }
}

} // namespace OsmosEngine
