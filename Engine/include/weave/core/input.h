#ifndef WEAVE_INPUT_H
#define WEAVE_INPUT_H

#include "weave/core/key_codes.h"
#include "weave/core/window.h"

#ifdef WEAVE_WINDOWING_BACKEND_GLFW
#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#endif

#include <cstdint>

namespace Weave {
    class Input {
    public:
        static void init(const Window& window);
        static void shutdown();

        static bool is_key_pressed(const KeyCode& key_code);
        static bool is_mouse_button_pressed(const MouseButton& mouse_button);

#ifdef WEAVE_WINDOWING_BACKEND_GLFW
        static KeyCode glfw_key_code_to_weave_key_code(int32_t glfw_key_code);
        static int32_t weave_key_code_to_glfw_key_code(const KeyCode& weave_key_code);

        static MouseButton glfw_mouse_button_to_weave_mouse_button(int32_t glfw_mouse_button);
        static int32_t weave_mouse_button_to_glfw_mouse_button(const MouseButton& weave_mouse_button);
    private:
        static GLFWwindow* glfw_window;
        static std::array<Weave::KeyCode, GLFW_KEY_LAST + 1> key_lookup_table;
        static std::array<Weave::MouseButton, GLFW_KEY_LAST + 1> mouse_button_lookup_table;
#endif
    };
}

#endif
