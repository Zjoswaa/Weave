#ifdef WEAVE_WINDOWING_BACKEND_GLFW

#include "weave/core/events/framebuffer_resize_event.h"
#include "weave/core/events/key_press_event.h"
#include "weave/core/events/key_release_event.h"
#include "weave/core/events/key_type_event.h"
#include "weave/core/events/mouse_button_press_event.h"
#include "weave/core/events/mouse_button_release_event.h"
#include "weave/core/events/mouse_move_event.h"
#include "weave/core/events/mouse_scroll_event.h"
#include "weave/core/events/window_close_event.h"
#include "weave/core/events/window_resize_event.h"
#include "weave/core/input.h"
#include "weave/core/key_codes.h"
#include "weave/core/log.h"
#include "weave/platform/glfw/glfw_window.h"
#include "weave/renderer/renderer.h"

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#ifdef WEAVE_PLATFORM_WINDOWS
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <dwmapi.h>
#endif
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Weave::GLFW {
    Window::Window(const WindowSpecification& spec) {
        this->window = nullptr;
        this->spec = spec;
        this->window_data = {};
    }

    Window::~Window() {
        this->shutdown();
    }

    bool Window::init() {
        this->window_data.title = this->spec.title;
        this->window_data.width = this->spec.width;
        this->window_data.height = this->spec.height;

        WEAVE_LOG_CORE_INFO("Creating window '{}' ({}x{})", this->spec.title, this->spec.width, this->spec.height);

        switch (Renderer::get_renderer_api()) {
            case RendererAPI::API::None:
                break;
            case RendererAPI::API::OpenGL:
                glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
                break;
            // case RendererAPI::API::Vulkan:
            //     glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
            //     break;
            default:
                break;
        }

        // glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
        glfwWindowHint(GLFW_DECORATED, this->spec.decorated ? GLFW_TRUE : GLFW_FALSE);
        glfwWindowHint(GLFW_RESIZABLE, this->spec.resizable ? GLFW_TRUE : GLFW_FALSE);

        if (this->spec.fullscreen) {
            GLFWmonitor* primary_monitor = glfwGetPrimaryMonitor();
            if (!primary_monitor) {
                WEAVE_LOG_CORE_ERROR_TAG("GLFW", "Failed to get primary monitor for fullscreen mode");
                return false;
            }
            const GLFWvidmode* mode = glfwGetVideoMode(primary_monitor);
            if (!mode) {
                WEAVE_LOG_CORE_ERROR_TAG("GLFW", "Failed to get video mode for primary monitor");
                return false;
            }

            glfwWindowHint(GLFW_RED_BITS, mode->redBits);
            glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
            glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
            glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

            this->window = glfwCreateWindow(mode->width, mode->height, this->window_data.title.c_str(), primary_monitor, nullptr);
        } else {
            this->window = glfwCreateWindow(static_cast<int>(this->spec.width), static_cast<int>(this->spec.height), this->window_data.title.c_str(), nullptr, nullptr);
        }

        if (!this->window) {
            WEAVE_LOG_CORE_ERROR_TAG("GLFW", "Failed to create window");
            return false;
        }

        glfwSetWindowUserPointer(this->window, &this->window_data);

#ifdef WEAVE_PLATFORM_WINDOWS
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
        HWND hwnd = glfwGetWin32Window(this->window);
        BOOL use_dark_mode = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &use_dark_mode, sizeof(use_dark_mode));
#endif

        // Set window icon
        {
            GLFWimage icons[6];
            int channels;

            icons[0].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_16.png").string().c_str(),
                                        &icons[0].width, &icons[0].height, &channels, 4);
            icons[1].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_32.png").string().c_str(),
                                        &icons[1].width, &icons[1].height, &channels, 4);
            icons[2].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_64.png").string().c_str(),
                                        &icons[2].width, &icons[2].height, &channels, 4);
            icons[3].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_128.png").string().c_str(),
                                        &icons[3].width, &icons[3].height, &channels, 4);
            icons[4].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_256.png").string().c_str(),
                                        &icons[4].width, &icons[4].height, &channels, 4);
            icons[5].pixels = stbi_load((std::filesystem::path(ASSETS_DIR) / "icons" / "W_512.png").string().c_str(),
                                        &icons[5].width, &icons[5].height, &channels, 4);

            if (icons[0].pixels && icons[1].pixels && icons[2].pixels && icons[3].pixels && icons[4].pixels && icons[5].pixels) {
                glfwSetWindowIcon(this->window, 6, icons);
            }

            if (icons[0].pixels) {
                stbi_image_free(icons[0].pixels);
            }
            if (icons[1].pixels) {
                stbi_image_free(icons[1].pixels);
            }
            if (icons[2].pixels) {
                stbi_image_free(icons[2].pixels);
            }
            if (icons[3].pixels) {
                stbi_image_free(icons[3].pixels);
            }
            if (icons[4].pixels) {
                stbi_image_free(icons[4].pixels);
            }
            if (icons[5].pixels) {
                stbi_image_free(icons[5].pixels);
            }
        }

        {
            int window_width, window_height;
            glfwGetWindowSize(this->window, &window_width, &window_height);
            this->window_data.width = window_width;
            this->window_data.height = window_height;

            int framebuffer_width, framebuffer_height;
            glfwGetFramebufferSize(this->window, &framebuffer_width , &framebuffer_height);
            this->window_data.framebuffer_width = framebuffer_width;
            this->window_data.framebuffer_height = framebuffer_height;
        }

        // WEAVE_LOG_DEBUG("{} {}", this->window_data.width, this->window_data.height);
        // WEAVE_LOG_DEBUG("{} {}", this->window_data.framebuffer_width, this->window_data.framebuffer_height);

        if (glfwRawMouseMotionSupported()) {
            glfwSetInputMode(this->window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        } else {
            WEAVE_LOG_CORE_WARN_TAG("Platform", "Raw mouse motion not supported");
        }

        // -- GLFW Callbacks --
        glfwSetFramebufferSizeCallback(this->window, [](GLFWwindow* window, int width, int height) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            data.framebuffer_width = width;
            data.framebuffer_height = height;
            Weave::FramebufferResizeEvent event(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
            data.event_callback(event);
        });

        glfwSetWindowSizeCallback(this->window, [](GLFWwindow* window, int width, int height) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            data.width = width;
            data.height = height;
            // Weave::WindowResizeEvent event(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
            // data.event_callback(event);
        });

        glfwSetWindowCloseCallback(this->window, [](GLFWwindow* window) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            Weave::WindowCloseEvent event;
            data.event_callback(event);
        });

        glfwSetKeyCallback(this->window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            if (key < 0 || key > GLFW_KEY_LAST) {
                WEAVE_LOG_CORE_WARN_TAG("GLFW", "Key code {} is out of range (0-{})", key, GLFW_KEY_LAST);
                return;
            }

            const Weave::KeyCode keycode = Input::glfw_key_code_to_weave_key_code(key);

            if (keycode == Weave::KeyCode::Unknown) {
                WEAVE_LOG_CORE_WARN_TAG("GLFW", "Unknown keycode {}", key);
                return;
            }

            switch (action) {
                case GLFW_PRESS: {
                    data.key_repeat_counts[key] = 0;

                    Weave::KeyPressEvent event(keycode, 0);
                    data.event_callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    data.key_repeat_counts[key] = 0;

                    Weave::KeyReleaseEvent event(keycode);
                    data.event_callback(event);
                    break;
                }
                case GLFW_REPEAT: {
                    data.key_repeat_counts[key]++;

                    Weave::KeyPressEvent event(keycode, data.key_repeat_counts[key]);
                    data.event_callback(event);
                    break;
                }
                default:
                    break;
            }
        });

        glfwSetCharCallback(this->window, [](GLFWwindow* window, unsigned int codepoint) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            Weave::KeyTypeEvent event(codepoint);
            data.event_callback(event);
        });

        glfwSetCursorPosCallback(this->window, [](GLFWwindow* window, double xpos, double ypos) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            double dx = 0.0, dy = 0.0;
            if (data.mouse_pos_valid) {
                dx = xpos - data.last_mouse_x;
                dy = ypos - data.last_mouse_y;
            }
            data.last_mouse_x = xpos;
            data.last_mouse_y = ypos;
            data.mouse_pos_valid = true;

            Weave::MouseMoveEvent event(xpos, ypos, dx, dy);
            data.event_callback(event);
        });

        glfwSetScrollCallback(this->window, [](GLFWwindow* window, double xoffset, double yoffset) {
            WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            Weave::MouseScrollEvent event(xoffset, yoffset);
            data.event_callback(event);
        });

        glfwSetCursorEnterCallback(this->window, [](GLFWwindow* window, int entered) {
            static_cast<WindowData*>(glfwGetWindowUserPointer(window))->mouse_pos_valid = false;
        });

        glfwSetWindowFocusCallback(this->window, [](GLFWwindow* window, int focused) {
            static_cast<WindowData*>(glfwGetWindowUserPointer(window))->mouse_pos_valid = false;
        });

        glfwSetMouseButtonCallback(this->window, [](GLFWwindow* window, int button, int action, int mods) {
            const WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(window));

            if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) {
                WEAVE_LOG_CORE_WARN_TAG("GLFW", "Mouse button {} is out of range (0-{})", button, GLFW_MOUSE_BUTTON_LAST);
                return;
            }

            const Weave::MouseButton mouse_button = Input::glfw_mouse_button_to_weave_mouse_button(button);

            if (mouse_button == Weave::MouseButton::Unknown) {
                WEAVE_LOG_CORE_WARN_TAG("GLFW", "Unknown mouse button {}", button);
                return;
            }

            switch (action) {
                case GLFW_PRESS: {
                    Weave::MouseButtonPressEvent event(mouse_button);
                    data.event_callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    Weave::MouseButtonReleaseEvent event(mouse_button);
                    data.event_callback(event);
                    break;
                }
                default:
                    break;
            }
        });

        return true;
    }

    void Window::process_events() {
        glfwPollEvents();
    }

    void Window::swap_buffers() {
        glfwSwapBuffers(this->window);
    }

    void Window::maximize() const {
        glfwMaximizeWindow(this->window);
    }

    void Window::center() const {
        const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
        const uint32_t x = mode->width / 2 - this->window_data.width / 2;
        const uint32_t y = mode->height / 2 - this->window_data.height / 2;
        glfwSetWindowPos(this->window, static_cast<int>(x), static_cast<int>(y));
    }

    void Window::set_resizable(const bool resizable) const {
        glfwSetWindowAttrib(this->window, GLFW_RESIZABLE, resizable ? GLFW_TRUE : GLFW_FALSE);
    }

    void Window::shutdown() {
        WEAVE_LOG_CORE_INFO("Destroying window '{}'", this->spec.title);

        glfwDestroyWindow(this->window);
        this->window = nullptr;
    }
}

#endif // WEAVE_WINDOWING_BACKEND_GLFW
