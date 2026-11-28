#include "sandbox_layer.h"
#include "weave/core/log.h"
#include "weave/core/version.h"
#include "weave/renderer/buffer_layout.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

#include <glad/glad.h>
#include <imgui.h>

SandboxLayer::SandboxLayer() : Weave::Layer("SandboxLayer") { }

void SandboxLayer::on_attach() {
    this->vertex_array.reset(Weave::VertexArray::create());

    float vertices[7 * 3] = {
        -0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.2f, 1.f,
         0.5f, -0.5f, 0.0f, 0.2f, 0.8f, 0.2f, 1.f,
         0.0f,  0.5f, 0.0f, 0.2f, 0.2f, 0.8f, 1.f
    };
    this->vertex_buffer.reset(Weave::VertexBuffer::create(vertices, sizeof(vertices)));

    {
        Weave::BufferLayout layout = {
            { Weave::ShaderDataType::Float3, "aPos" },
            { Weave::ShaderDataType::Float4, "aColor" }
        };

        this->vertex_buffer->set_layout(layout);
    }

    this->vertex_array->add_vertex_buffer(this->vertex_buffer);

    uint32_t indices[3] {
        0, 1, 2
    };
    this->index_buffer.reset(Weave::IndexBuffer::create(indices, 3));

    this->vertex_array->set_index_buffer(this->index_buffer);

    this->shader.reset(Weave::Shader::create((std::filesystem::path(ASSETS_DIR) / "shaders" / "vertex_shader.glsl"), (std::filesystem::path(ASSETS_DIR) / "shaders" / "fragment_shader.glsl")));

    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
}

void SandboxLayer::on_detach() { }

void SandboxLayer::on_update() {
    this->shader->bind();
    this->vertex_array->bind();
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(this->index_buffer->get_count()), GL_UNSIGNED_INT, nullptr);
}

void SandboxLayer::on_event(Weave::Event& event) {
    // WEAVE_LOG_INFO_TAG("Sandbox Layer", "{}", event.to_string());
}

void SandboxLayer::on_imgui_render() {
    static bool show_demo_window = true;
    if (show_demo_window) {
        ImGui::ShowDemoWindow(&show_demo_window);
    }

    ImGui::Begin("Renderer", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
    ImGui::Text("Renderer: %s", glGetString(GL_RENDERER));
    ImGui::Text("Version: %s", glGetString(GL_VERSION));
    ImGui::End();

    ImGui::Begin("Weave", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("Version: %s", WEAVE_VERSION);
    ImGui::End();
}
