#ifndef WEAVE_RENDERER_H
#define WEAVE_RENDERER_H

#include "weave/renderer/renderer_api.h"
#include "weave/renderer/vertex_array.h"

#include "glm/glm.hpp"

namespace Weave {
    class Renderer {
    public:
        inline static RendererAPI::API get_renderer_api() { return RendererAPI::get_api(); }

        static void init();
        static void shutdown();

        static void clear(const glm::vec4& color);
        static void submit(const std::shared_ptr<VertexArray> &vertex_array);

    private:
        static RendererAPI* renderer_api;
    };
}

#endif
