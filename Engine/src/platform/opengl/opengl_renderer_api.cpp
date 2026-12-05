#include "weave/platform/opengl/opengl_renderer_api.h"
#include "weave/renderer/vertex_array.h"

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#include "glad/glad.h"
#include "weave/core/application.h"

namespace Weave::OpenGL {
    RendererAPI::RendererAPI() {
        WEAVE_LOG_CORE_INFO("Creating OpenGL context");

        glfwMakeContextCurrent(static_cast<GLFWwindow*>(Application::get().get_window().get_native_window()));

        int success = gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
        if (!success) {
            WEAVE_LOG_CORE_CRITICAL_TAG("GLAD", "Failed to initialize");
            return;
        }

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        WEAVE_LOG_CORE_INFO("OpenGL Info:");
        WEAVE_LOG_CORE_INFO("  Version: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
        WEAVE_LOG_CORE_INFO("  Vendor:  {}", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
        WEAVE_LOG_CORE_INFO("  Device:  {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));;
    }

    RendererAPI::~RendererAPI() {
        WEAVE_LOG_CORE_INFO("Destroying OpenGL context");
        glfwMakeContextCurrent(nullptr);
    }

    void RendererAPI::clear(const glm::vec4& color) {
        glClearColor(color.r, color.g, color.b, color.a);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void RendererAPI::draw_indexed(const std::shared_ptr<VertexArray> &vertex_array) {
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(vertex_array->get_index_buffer()->get_count()), GL_UNSIGNED_INT, nullptr);
    }
}
