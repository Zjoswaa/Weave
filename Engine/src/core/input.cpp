#include "weave/core/input.h"
#include "weave/core/log.h"

#include "weave/PCH.h"

#ifdef WEAVE_WINDOWING_BACKEND_GLFW
#include <GLFW/glfw3.h>

namespace {
    struct KeyMapping {
        int32_t glfw;
        Weave::KeyCode weave;
    };

    struct MouseMapping {
        int32_t glfw;
        Weave::MouseButton weave;
    };

    constexpr KeyMapping key_mappings[] = {
        {.glfw = GLFW_KEY_A, .weave = Weave::KeyCode::A},
        {.glfw = GLFW_KEY_B, .weave = Weave::KeyCode::B},
        {.glfw = GLFW_KEY_C, .weave = Weave::KeyCode::C},
        {.glfw = GLFW_KEY_D, .weave = Weave::KeyCode::D},
        {.glfw = GLFW_KEY_E, .weave = Weave::KeyCode::E},
        {.glfw = GLFW_KEY_F, .weave = Weave::KeyCode::F},
        {.glfw = GLFW_KEY_G, .weave = Weave::KeyCode::G},
        {.glfw = GLFW_KEY_H, .weave = Weave::KeyCode::H},
        {.glfw = GLFW_KEY_I, .weave = Weave::KeyCode::I},
        {.glfw = GLFW_KEY_J, .weave = Weave::KeyCode::J},
        {.glfw = GLFW_KEY_K, .weave = Weave::KeyCode::K},
        {.glfw = GLFW_KEY_L, .weave = Weave::KeyCode::L},
        {.glfw = GLFW_KEY_M, .weave = Weave::KeyCode::M},
        {.glfw = GLFW_KEY_N, .weave = Weave::KeyCode::N},
        {.glfw = GLFW_KEY_O, .weave = Weave::KeyCode::O},
        {.glfw = GLFW_KEY_P, .weave = Weave::KeyCode::P},
        {.glfw = GLFW_KEY_Q, .weave = Weave::KeyCode::Q},
        {.glfw = GLFW_KEY_R, .weave = Weave::KeyCode::R},
        {.glfw = GLFW_KEY_S, .weave = Weave::KeyCode::S},
        {.glfw = GLFW_KEY_T, .weave = Weave::KeyCode::T},
        {.glfw = GLFW_KEY_U, .weave = Weave::KeyCode::U},
        {.glfw = GLFW_KEY_V, .weave = Weave::KeyCode::V},
        {.glfw = GLFW_KEY_W, .weave = Weave::KeyCode::W},
        {.glfw = GLFW_KEY_X, .weave = Weave::KeyCode::X},
        {.glfw = GLFW_KEY_Y, .weave = Weave::KeyCode::Y},
        {.glfw = GLFW_KEY_Z, .weave = Weave::KeyCode::Z},
        {.glfw = GLFW_KEY_1, .weave = Weave::KeyCode::D1},
        {.glfw = GLFW_KEY_2, .weave = Weave::KeyCode::D2},
        {.glfw = GLFW_KEY_3, .weave = Weave::KeyCode::D3},
        {.glfw = GLFW_KEY_4, .weave = Weave::KeyCode::D4},
        {.glfw = GLFW_KEY_5, .weave = Weave::KeyCode::D5},
        {.glfw = GLFW_KEY_6, .weave = Weave::KeyCode::D6},
        {.glfw = GLFW_KEY_7, .weave = Weave::KeyCode::D7},
        {.glfw = GLFW_KEY_8, .weave = Weave::KeyCode::D8},
        {.glfw = GLFW_KEY_9, .weave = Weave::KeyCode::D9},
        {.glfw = GLFW_KEY_0, .weave = Weave::KeyCode::D0},
        {.glfw = GLFW_KEY_ENTER, .weave = Weave::KeyCode::Return},
        {.glfw = GLFW_KEY_ESCAPE, .weave = Weave::KeyCode::Escape},
        {.glfw = GLFW_KEY_BACKSPACE, .weave = Weave::KeyCode::Backspace},
        {.glfw = GLFW_KEY_TAB, .weave = Weave::KeyCode::Tab},
        {.glfw = GLFW_KEY_SPACE, .weave = Weave::KeyCode::Space},
        {.glfw = GLFW_KEY_MINUS, .weave = Weave::KeyCode::Minus},
        {.glfw = GLFW_KEY_EQUAL, .weave = Weave::KeyCode::Equal},
        {.glfw = GLFW_KEY_LEFT_BRACKET, .weave = Weave::KeyCode::LeftBracket},
        {.glfw = GLFW_KEY_RIGHT_BRACKET, .weave = Weave::KeyCode::RightBracket},
        {.glfw = GLFW_KEY_BACKSLASH, .weave = Weave::KeyCode::Backslash},
        {.glfw = GLFW_KEY_SEMICOLON, .weave = Weave::KeyCode::Semicolon},
        {.glfw = GLFW_KEY_APOSTROPHE, .weave = Weave::KeyCode::Apostrophe},
        {.glfw = GLFW_KEY_GRAVE_ACCENT, .weave = Weave::KeyCode::Grave},
        {.glfw = GLFW_KEY_COMMA, .weave = Weave::KeyCode::Comma},
        {.glfw = GLFW_KEY_PERIOD, .weave = Weave::KeyCode::Period},
        {.glfw = GLFW_KEY_SLASH, .weave = Weave::KeyCode::Slash},
        {.glfw = GLFW_KEY_CAPS_LOCK, .weave = Weave::KeyCode::CapsLock},
        {.glfw = GLFW_KEY_SCROLL_LOCK, .weave = Weave::KeyCode::ScrollLock},
        {.glfw = GLFW_KEY_NUM_LOCK, .weave = Weave::KeyCode::NumLock},
        {.glfw = GLFW_KEY_PRINT_SCREEN, .weave = Weave::KeyCode::PrintScreen},
        {.glfw = GLFW_KEY_PAUSE, .weave = Weave::KeyCode::Pause},
        {.glfw = GLFW_KEY_F1, .weave = Weave::KeyCode::F1},
        {.glfw = GLFW_KEY_F2, .weave = Weave::KeyCode::F2},
        {.glfw = GLFW_KEY_F3, .weave = Weave::KeyCode::F3},
        {.glfw = GLFW_KEY_F4, .weave = Weave::KeyCode::F4},
        {.glfw = GLFW_KEY_F5, .weave = Weave::KeyCode::F5},
        {.glfw = GLFW_KEY_F6, .weave = Weave::KeyCode::F6},
        {.glfw = GLFW_KEY_F7, .weave = Weave::KeyCode::F7},
        {.glfw = GLFW_KEY_F8, .weave = Weave::KeyCode::F8},
        {.glfw = GLFW_KEY_F9, .weave = Weave::KeyCode::F9},
        {.glfw = GLFW_KEY_F10, .weave = Weave::KeyCode::F10},
        {.glfw = GLFW_KEY_F11, .weave = Weave::KeyCode::F11},
        {.glfw = GLFW_KEY_F12, .weave = Weave::KeyCode::F12},
        {.glfw = GLFW_KEY_PAGE_UP, .weave = Weave::KeyCode::PageUp},
        {.glfw = GLFW_KEY_PAGE_DOWN, .weave = Weave::KeyCode::PageDown},
        {.glfw = GLFW_KEY_INSERT, .weave = Weave::KeyCode::Insert},
        {.glfw = GLFW_KEY_HOME, .weave = Weave::KeyCode::Home},
        {.glfw = GLFW_KEY_DELETE, .weave = Weave::KeyCode::Delete},
        {.glfw = GLFW_KEY_END, .weave = Weave::KeyCode::End},
        {.glfw = GLFW_KEY_LEFT, .weave = Weave::KeyCode::Left},
        {.glfw = GLFW_KEY_RIGHT, .weave = Weave::KeyCode::Right},
        {.glfw = GLFW_KEY_UP, .weave = Weave::KeyCode::Up},
        {.glfw = GLFW_KEY_DOWN, .weave = Weave::KeyCode::Down},
        {.glfw = GLFW_KEY_KP_DIVIDE, .weave = Weave::KeyCode::KeyPadDivide},
        {.glfw = GLFW_KEY_KP_MULTIPLY, .weave = Weave::KeyCode::KeyPadMultiply},
        {.glfw = GLFW_KEY_KP_SUBTRACT, .weave = Weave::KeyCode::KeyPadSubtract},
        {.glfw = GLFW_KEY_KP_ADD, .weave = Weave::KeyCode::KeyPadAdd},
        {.glfw = GLFW_KEY_KP_ENTER, .weave = Weave::KeyCode::KeyPadReturn},
        {.glfw = GLFW_KEY_KP_1, .weave = Weave::KeyCode::KeyPad1},
        {.glfw = GLFW_KEY_KP_2, .weave = Weave::KeyCode::KeyPad2},
        {.glfw = GLFW_KEY_KP_3, .weave = Weave::KeyCode::KeyPad3},
        {.glfw = GLFW_KEY_KP_4, .weave = Weave::KeyCode::KeyPad4},
        {.glfw = GLFW_KEY_KP_5, .weave = Weave::KeyCode::KeyPad5},
        {.glfw = GLFW_KEY_KP_6, .weave = Weave::KeyCode::KeyPad6},
        {.glfw = GLFW_KEY_KP_7, .weave = Weave::KeyCode::KeyPad7},
        {.glfw = GLFW_KEY_KP_8, .weave = Weave::KeyCode::KeyPad8},
        {.glfw = GLFW_KEY_KP_9, .weave = Weave::KeyCode::KeyPad9},
        {.glfw = GLFW_KEY_KP_0, .weave = Weave::KeyCode::KeyPad0},
        {.glfw = GLFW_KEY_KP_DECIMAL, .weave = Weave::KeyCode::KeyPadPeriod},
        {.glfw = GLFW_KEY_LEFT_CONTROL, .weave = Weave::KeyCode::LeftControl},
        {.glfw = GLFW_KEY_LEFT_SHIFT, .weave = Weave::KeyCode::LeftShift},
        {.glfw = GLFW_KEY_LEFT_ALT, .weave = Weave::KeyCode::LeftAlt},
        {.glfw = GLFW_KEY_LEFT_SUPER, .weave = Weave::KeyCode::LeftSuper},
        {.glfw = GLFW_KEY_RIGHT_CONTROL, .weave = Weave::KeyCode::RightControl},
        {.glfw = GLFW_KEY_RIGHT_SHIFT, .weave = Weave::KeyCode::RightShift},
        {.glfw = GLFW_KEY_RIGHT_ALT, .weave = Weave::KeyCode::RightAlt},
        {.glfw = GLFW_KEY_RIGHT_SUPER, .weave = Weave::KeyCode::RightSuper},
        {.glfw = GLFW_KEY_MENU, .weave = Weave::KeyCode::Menu},
    };

    constexpr MouseMapping mouse_mappings[] = {
        {.glfw = GLFW_MOUSE_BUTTON_LEFT, .weave = Weave::MouseButton::Left},
        {.glfw = GLFW_MOUSE_BUTTON_RIGHT, .weave = Weave::MouseButton::Right},
        {.glfw = GLFW_MOUSE_BUTTON_MIDDLE, .weave = Weave::MouseButton::Middle},
        {.glfw = GLFW_MOUSE_BUTTON_4, .weave = Weave::MouseButton::Button4},
        {.glfw = GLFW_MOUSE_BUTTON_5, .weave = Weave::MouseButton::Button5},
        {.glfw = GLFW_MOUSE_BUTTON_6, .weave = Weave::MouseButton::Button6},
        {.glfw = GLFW_MOUSE_BUTTON_7, .weave = Weave::MouseButton::Button7},
        {.glfw = GLFW_MOUSE_BUTTON_8, .weave = Weave::MouseButton::Button8}
    };

    constexpr auto make_glfw_to_weave_key_code() {
        std::array<Weave::KeyCode, GLFW_KEY_LAST + 1> table{};
        table.fill(Weave::KeyCode::Unknown);
        for (const KeyMapping& m : key_mappings) {
            table[m.glfw] = m.weave;
        }
        return table;
    }

    constexpr auto make_weave_to_glfw_key_code() {
        std::array<int32_t, static_cast<std::size_t>(WV_KEY_LAST) + 1> table{};
        table.fill(GLFW_KEY_UNKNOWN);
        for (const KeyMapping& m : key_mappings) {
            table[static_cast<std::size_t>(m.weave)] = m.glfw;
        }
        return table;
    }

    constexpr auto make_glfw_to_weave_mouse_button() {
        std::array<Weave::MouseButton, GLFW_MOUSE_BUTTON_LAST + 1> table{};
        table.fill(Weave::MouseButton::Unknown);
        for (const MouseMapping& m : mouse_mappings) {
            table[m.glfw] = m.weave;
        }
        return table;
    }

    constexpr auto make_weave_to_glfw_mouse_button() {
        std::array<int32_t, static_cast<std::size_t>(WV_MOUSE_BUTTON_LAST) + 1> table{};
        // GLFW does not have a GLFW_MOUSE_BUTTON_UNKNOWN
        table.fill(GLFW_KEY_UNKNOWN);
        for (const MouseMapping& m : mouse_mappings) {
            table[static_cast<std::size_t>(m.weave)] = m.glfw;
        }
        return table;
    }

    constexpr auto glfw_to_weave_key_code = make_glfw_to_weave_key_code();
    constexpr auto weave_to_glfw_key_code = make_weave_to_glfw_key_code();

    constexpr auto glfw_to_weave_mouse_button = make_glfw_to_weave_mouse_button();
    constexpr auto weave_to_glfw_mouse_button = make_weave_to_glfw_mouse_button();
}

namespace Weave {
    GLFWwindow* Input::glfw_window = nullptr;

    void Input::init(const Window &window) {
        WEAVE_LOG_CORE_INFO_TAG("Input", "Initializing");
        glfw_window = static_cast<GLFWwindow*>(window.get_native_window());
    }

    void Input::shutdown() {
        WEAVE_LOG_CORE_INFO_TAG("Input", "Shutting down");
        glfw_window = nullptr;
    }

    bool Input::is_key_pressed(const KeyCode& key_code) {
        const int32_t glfw_key = weave_key_code_to_glfw_key_code(key_code);
        if (glfw_key == GLFW_KEY_UNKNOWN) {
            return false;
        }

        return glfwGetKey(glfw_window, glfw_key) == GLFW_PRESS;
    }

    bool Input::is_mouse_button_pressed(const MouseButton& mouse_button) {
        const int32_t glfw_mouse_button = weave_mouse_button_to_glfw_mouse_button(mouse_button);
        if (glfw_mouse_button == GLFW_KEY_UNKNOWN) {
            return false;
        }

        return glfwGetMouseButton(glfw_window, glfw_mouse_button) == GLFW_PRESS;
    }

    KeyCode Input::glfw_key_code_to_weave_key_code(const int32_t glfw_key_code) {
        if (glfw_key_code < 0 || glfw_key_code >= static_cast<int32_t>(glfw_to_weave_key_code.size())) {
            return Weave::KeyCode::Unknown;
        }
        return glfw_to_weave_key_code[glfw_key_code];
    }

    int32_t Input::weave_key_code_to_glfw_key_code(const KeyCode& weave_key_code) {
        const auto index = static_cast<std::size_t>(weave_key_code);
        if (index >= weave_to_glfw_key_code.size()) {
            return GLFW_KEY_UNKNOWN;
        }
        return weave_to_glfw_key_code[index];
    }

    MouseButton Input::glfw_mouse_button_to_weave_mouse_button(const int32_t glfw_mouse_button) {
        if (glfw_mouse_button < 0 || glfw_mouse_button >= static_cast<int32_t>(glfw_to_weave_mouse_button.size())) {
            return Weave::MouseButton::Unknown;
        }
        return glfw_to_weave_mouse_button[glfw_mouse_button];
    }

    int32_t Input::weave_mouse_button_to_glfw_mouse_button(const MouseButton& weave_mouse_button) {
        const auto index = static_cast<std::size_t>(weave_mouse_button);
        if (index >= weave_to_glfw_mouse_button.size()) {
            // GLFW does not have a GLFW_MOUSE_BUTTON_UNKNOWN
            return GLFW_KEY_UNKNOWN;
        }
        return weave_to_glfw_mouse_button[index];
    }
}
#endif
