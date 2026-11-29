#include "weave/platform/opengl/opengl_renderer_api.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"

namespace Weave {
    RendererAPI::API RendererAPI::api = RendererAPI::API::OpenGL;

    RendererAPI *RendererAPI::create() {
        switch (Renderer::get_renderer_api()) {
#ifdef WEAVE_HAS_OPENGL
            case RendererAPI::API::OpenGL:
                return new OpenGL::RendererAPI();
#endif
            case RendererAPI::API::None:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "RendererAPI::None selected when creating renderer API");
                return nullptr;
            default:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "Invalid RendererAPI selected when creating renderer API");
                return nullptr;
        }
    }
}
