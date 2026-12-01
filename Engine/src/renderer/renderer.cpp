#include "weave/core/log.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"

namespace Weave {
    RendererAPI* Renderer::renderer_api = nullptr;
    Renderer::SceneData* Renderer::scene_data = nullptr;

    void Renderer::init() {
        WEAVE_LOG_CORE_INFO_TAG("Renderer", "Initializing");
        renderer_api = RendererAPI::create();
        scene_data = new SceneData;
    }

    void Renderer::shutdown() {
        WEAVE_LOG_CORE_INFO_TAG("Renderer", "Shutting down");
        delete renderer_api;
        renderer_api = nullptr;
        delete scene_data;
        scene_data = nullptr;
    }

    void Renderer::begin_scene(const Camera& camera) {
        scene_data->view_projection_matrix = camera.get_view_projection_matrix();
    }

    void Renderer::end_scene() {

    }

    void Renderer::clear(const glm::vec4& color) {
        renderer_api->clear(color);
    }

    void Renderer::submit(const std::shared_ptr<VertexArray> &vertex_array, const std::shared_ptr<Shader>& shader, const glm::mat4& transform) {
        shader->bind();
        shader->set_mat4("uViewProjection", scene_data->view_projection_matrix);
        shader->set_mat4("uTransform", transform);

        vertex_array->bind();
        renderer_api->draw_indexed(vertex_array);
    }
}
