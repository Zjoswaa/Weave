#ifndef WEAVE_RENDERER_H
#define WEAVE_RENDERER_H

#include "weave/renderer/camera.h"
#include "weave/renderer/renderer_api.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"

#include "glm/glm.hpp"

namespace Weave {
    class Renderer {
    public:
        inline static RendererAPI::API get_renderer_api() { return RendererAPI::get_api(); }

        static void init();
        static void shutdown();

        static void begin_scene(const Camera& camera);
        static void end_scene();

        static void clear(const glm::vec4& color);
        static void submit(const std::shared_ptr<VertexArray>& vertex_array, const std::shared_ptr<Shader>& shader, const glm::mat4& transform = glm::mat4(1.f));

    private:
        static RendererAPI* renderer_api;

        struct SceneData {
            glm::mat4 view_projection_matrix {1.f };
        };

        static SceneData* scene_data;
    };
}

#endif
