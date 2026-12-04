#include "weave/core/log.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"
#include "weave/renderer/shader.h"
#include "weave/platform/opengl/opengl_shader.h"

namespace Weave {
    Shader* Shader::create(const std::filesystem::path &vertex_shader_path, const std::filesystem::path &fragment_shader_path) {
        switch (Renderer::get_renderer_api()) {
#ifdef WEAVE_HAS_OPENGL
            case RendererAPI::API::OpenGL:
                return new OpenGL::Shader(vertex_shader_path, fragment_shader_path);
#endif
            case RendererAPI::API::None:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "RendererAPI::None selected when creating shader");
                return nullptr;
            default:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "Invalid RendererAPI selected when creating shader");
                return nullptr;
        }
    }
}
