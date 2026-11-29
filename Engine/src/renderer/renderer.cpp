#include "weave/core/log.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"

namespace Weave {
    RendererAPI* Renderer::renderer_api = nullptr;

    void Renderer::init() {
        WEAVE_LOG_CORE_INFO_TAG("Renderer", "Initializing");
        renderer_api = RendererAPI::create();
    }

    void Renderer::shutdown() {
        WEAVE_LOG_CORE_INFO_TAG("Renderer", "Shutting down");
        delete renderer_api;
        renderer_api = nullptr;
    }

    void Renderer::clear(const glm::vec4 &color) {
        renderer_api->clear(color);
    }

    void Renderer::submit(const std::shared_ptr<VertexArray> &vertex_array) {
        vertex_array->bind();
        renderer_api->draw_indexed(vertex_array);
    }
}
