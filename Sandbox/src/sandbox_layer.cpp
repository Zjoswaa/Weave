#include "sandbox_layer.h"
#include "weave/core/events/framebuffer_resize_event.h"
#include "weave/core/log.h"
#include "weave/core/version.h"
#include "weave/renderer/buffer_layout.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

#include <glad/glad.h>
#include <imgui.h>

#include "imgui_internal.h"
#include "weave/core/events/key_press_event.h"
#include "weave/core/events/mouse_scroll_event.h"

SandboxLayer::SandboxLayer() : Weave::Layer("SandboxLayer") { }

void SandboxLayer::on_attach() {
    this->vertex_array.reset(Weave::VertexArray::create());

    float vertices[7 * 3] = {
        -0.5f, -0.5f, -1.0f, 0.8f, 0.2f, 0.2f, 1.f,
         0.5f, -0.5f, -1.0f, 0.2f, 0.8f, 0.2f, 1.f,
         0.0f,  0.5f, -1.0f, 0.2f, 0.2f, 0.8f, 1.f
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
    Weave::Renderer::clear(this->clear_color);

    Weave::Renderer::begin_scene(this->camera);

    Weave::Renderer::submit(this->vertex_array, this->shader);

    Weave::Renderer::end_scene();
}

void SandboxLayer::on_event(Weave::Event& event) {
    // WEAVE_LOG_INFO_TAG("Sandbox Layer", "{}", event.to_string());
    Weave::EventDispatcher dispatcher(event);
    dispatcher.dispatch<Weave::FramebufferResizeEvent>([this](const Weave::FramebufferResizeEvent &e) {
        this->camera.set_viewport_size(e.get_width(), e.get_height());
        return false;
    });

    dispatcher.dispatch<Weave::MouseScrollEvent>([this](const Weave::MouseScrollEvent &e) {
        if (this->camera.get_projection_type() == Weave::Camera::ProjectionType::Perspective) {
            this->camera.set_perspective_fov(this->camera.get_perspective_fov() - e.get_y_offset());
        } else {
            this->camera.set_orthographic_size(this->camera.get_orthographic_size() - e.get_y_offset());
        }

        return false;
    });
}

void SandboxLayer::on_imgui_render() {
    static bool show_demo_window = true;
    if (show_demo_window) {
        ImGui::ShowDemoWindow(&show_demo_window);
    }

    ImGui::SetNextWindowPos(ImVec2{10, 10}, ImGuiCond_FirstUseEver);
    ImGui::Begin("Weave", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("Version: %s", WEAVE_VERSION_FULL);
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2{10, 76}, ImGuiCond_FirstUseEver);
    ImGui::Begin("Renderer", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("API: %s", Weave::RendererAPI::api_to_string(Weave::RendererAPI::get_api()).c_str());
    ImGui::Text("Version: %s", glGetString(GL_VERSION));
    ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
    ImGui::Text("Device: %s", glGetString(GL_RENDERER));
    ImGui::End();

    ImGui::SetNextWindowPos(ImVec2{10, 214}, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2{422, 128}, ImGuiCond_FirstUseEver);
    ImGui::Begin("Camera");
    static constexpr const char* projection_types[] = {"Perspective", "Orthographic"};
    int current_projection = static_cast<int>(this->camera.get_projection_type());
    if (ImGui::Combo("Projection", &current_projection, projection_types, IM_ARRAYSIZE(projection_types))) {
        this->camera.set_projection_type(static_cast<Weave::Camera::ProjectionType>(current_projection));
    }

    glm::vec3 position = this->camera.get_position();
    // if (ImGui::DragFloat3("Position", &position.x, 0.001f)) {
    //     this->camera.set_position(position);
    // }

    glm::vec3 rotation = this->camera.get_rotation();
    // if (ImGui::DragFloat3("Rotation", &rotation.x, 0.1f)) {
    //     this->camera.set_rotation(rotation);
    // }

    // ===
    if (ImGui::BeginTable("translate", 2, ImGuiTableFlags_None))
    {
        ImGui::TableSetupColumn("label", ImGuiTableColumnFlags_WidthFixed, ImGui::CalcTextSize("Position").x + 16);
        ImGui::TableSetupColumn("values", ImGuiTableColumnFlags_WidthStretch);

        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("Position");

        ImGui::TableNextColumn();
        ImGui::PushMultiItemsWidths(3, ImGui::GetContentRegionAvail().x);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.8f, .1f, .15f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.9f, .2f, .2f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.8f, .1f, .15f, 1.f});
        if (ImGui::DragFloat("##posx", &position.x, 0.001f, 0.0f, 0.0f, "%.3f")) {
            this->camera.set_position(position);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.2f, .7f, .2f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.3f, .8f, .3f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.2f, .7f, .2f, 1.f});
        if (ImGui::DragFloat("##posy", &position.y, 0.001f, 0.0f, 0.0f, "%.3f")) {
            this->camera.set_position(position);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.1f, .25f, .8f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.2f, .35f, .9f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.1f, .25f, .8f, 1.f});
        if (ImGui::DragFloat("##posz", &position.z, 0.001f, 0.0f, 0.0f, "%.3f")) {
            this->camera.set_position(position);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted("Rotation");

        ImGui::TableNextColumn();
        ImGui::PushMultiItemsWidths(3, ImGui::GetContentRegionAvail().x);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.8f, .1f, .15f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.9f, .2f, .2f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.8f, .1f, .15f, 1.f});
        if (ImGui::DragFloat("##rotx", &rotation.x, 0.1f, 0.0f, 0.0f, "%.1f")) {
            this->camera.set_rotation(rotation);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.2f, .7f, .2f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.3f, .8f, .3f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.2f, .7f, .2f, 1.f});
        if (ImGui::DragFloat("##roty", &rotation.y, 0.1f, 0.0f, 0.0f, "%.1f")) {
            this->camera.set_rotation(rotation);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::SameLine(0.0f, ImGui::GetStyle().ItemInnerSpacing.x);
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4{.1f, .25f, .8f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4{.2f, .35f, .9f, 1.f});
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4{.1f, .25f, .8f, 1.f});
        if (ImGui::DragFloat("##rotz", &rotation.z, 0.1f, 0.0f, 0.0f, "%.1f")) {
            this->camera.set_rotation(rotation);
        }
        ImGui::PopStyleColor(3);
        ImGui::PopItemWidth();

        ImGui::EndTable();
    }
    // ===

    if (this->camera.get_projection_type() == Weave::Camera::ProjectionType::Perspective) {
        float fov = this->camera.get_perspective_fov();
        if (ImGui::SliderFloat("FOV", &fov, 1.f, 120.f)) {
            this->camera.set_perspective_fov(fov);
        }
    } else {
        float size = this->camera.get_orthographic_size();
        if (ImGui::SliderFloat("Size", &size, 1.f, 100.f)) {
            this->camera.set_orthographic_size(size);
        }
    }
    ImGui::End();

    ImGui::Begin("Settings");
    ImGui::ColorPicker3("Clear color", (float*)&this->clear_color, ImGuiColorEditFlags_PickerHueWheel);
    ImGui::End();
}
