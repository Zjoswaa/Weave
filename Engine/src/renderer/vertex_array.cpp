#include "weave/platform/opengl/opengl_vertex_array.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"
#include "weave/renderer/vertex_array.h"

namespace Weave {
    VertexArray* VertexArray::create() {
        switch (Renderer::get_renderer_api()) {
#ifdef WEAVE_HAS_OPENGL
            case RendererAPI::API::OpenGL:
                return new OpenGL::VertexArray();
#endif
            case RendererAPI::API::None:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "RendererAPI::None selected when creating vertex array");
                return nullptr;
            default:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "Invalid RendererAPI selected when creating vertex array");
                return nullptr;
        }
    }
}
