#include "weave/renderer/texture.h"

#include "weave/platform/opengl/opengl_texture.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"

namespace Weave {
    Texture2D* Texture2D::create(const std::filesystem::path &path, const TextureSpecification& spec) {
        switch (Renderer::get_renderer_api()) {
#ifdef WEAVE_HAS_OPENGL
            case RendererAPI::API::OpenGL:
                return new OpenGL::Texture2D(path, spec);
#endif
            case RendererAPI::API::None:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "RendererAPI::None selected when creating texture");
                return nullptr;
            default:
                WEAVE_LOG_CORE_CRITICAL_TAG("Renderer", "Invalid RendererAPI selected when creating texture");
                return nullptr;
        }
    }
}
