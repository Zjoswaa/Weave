#ifndef WEAVE_SANDBOX_LAYER_H
#define WEAVE_SANDBOX_LAYER_H

#include "weave/core/layer.h"
#include "weave/core/timestep.h"
#include "weave/renderer/camera.h"
#include "weave/renderer/index_buffer.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

#include "glm/glm.hpp"

class SandboxLayer : public Weave::Layer {
public:
    SandboxLayer();
    virtual ~SandboxLayer() = default;

    void on_attach() override;
    void on_detach() override;
    void on_update(const Weave::Timestep& delta) override;
    void on_event(Weave::Event& event) override;
    void on_imgui_render() override;

private:
    std::shared_ptr<Weave::VertexArray> vertex_array;
    std::shared_ptr<Weave::VertexBuffer> vertex_buffer;
    std::shared_ptr<Weave::IndexBuffer> index_buffer;
    std::shared_ptr<Weave::Shader> shader;

    Weave::Camera camera;
    glm::vec4 clear_color {0.21568627450980393f, 0.2823529411764706f, 0.39215686274509803f, 1.f};

    glm::vec3 position { 0.f };
    glm::vec3 rotation { 0.f };
    glm::vec3 scale { 1.f };

    glm::mat4 transform{ 1.f };
};

#endif
