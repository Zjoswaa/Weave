#ifndef WEAVE_OPENGL_RENDERER_API_H
#define WEAVE_OPENGL_RENDERER_API_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/renderer/renderer_api.h"

#include "glm/glm.hpp"

namespace Weave::OpenGL {
    class RendererAPI : public Weave::RendererAPI {
    public:
        RendererAPI();
        ~RendererAPI() override;

        void clear(const glm::vec4& color) override;
        void draw_indexed(const std::shared_ptr<VertexArray> &vertex_array) override;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif // WEAVE_OPENGL_RENDERER_API_H
