#ifndef WEAVE_SANDBOX_LAYER_H
#define WEAVE_SANDBOX_LAYER_H

#include "weave/core/layer.h"
#include "weave/renderer/camera.h"
#include "weave/renderer/index_buffer.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

class SandboxLayer : public Weave::Layer {
public:
    SandboxLayer();
    virtual ~SandboxLayer() = default;

    void on_attach() override;
    void on_detach() override;
    void on_update() override;
    void on_event(Weave::Event& event) override;
    void on_imgui_render() override;

private:
    std::shared_ptr<Weave::VertexArray> vertex_array;
    std::shared_ptr<Weave::VertexBuffer> vertex_buffer;
    std::shared_ptr<Weave::IndexBuffer> index_buffer;
    std::shared_ptr<Weave::Shader> shader;

    Weave::Camera camera;
    glm::vec3 camera_position{0.0f, 0.0f, 1.0f};
};

#endif
