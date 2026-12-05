#include "sandbox_layer.h"
#include "weave/core/events/framebuffer_resize_event.h"
#include "weave/core/input.h"
#include "weave/core/log.h"
#include "weave/core/version.h"
#include "weave/core/events/key_press_event.h"
#include "weave/core/events/mouse_scroll_event.h"
#include "weave/renderer/buffer_layout.h"
#include "weave/renderer/renderer.h"
#include "weave/renderer/renderer_api.h"
#include "weave/renderer/shader.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

#include "glad/glad.h"
#include "imgui.h"
#include "imgui_internal.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/quaternion.hpp"

static bool drag_vec3(const char* label, glm::vec3& value, float speed = 0.1f, float label_width = 80.f) {
    static constexpr ImU32 axis_colors[3] = {
        IM_COL32(204, 25, 38, 255),
        IM_COL32(51, 178, 51, 255),
        IM_COL32(25, 64, 204, 255)
    };

    bool changed = false;
    ImGui::PushID(label);

    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(label);
    ImGui::SameLine(label_width);

    const ImGuiStyle& style = ImGui::GetStyle();
    const float spacing = style.ItemInnerSpacing.x;
    const float item_width = (ImGui::GetContentRegionAvail().x - spacing * 2.f) / 3.f;

    for (int i = 0; i < 3; ++i) {
        ImGui::PushID(i);
        if (i > 0) ImGui::SameLine(0.f, spacing);

        ImGui::SetNextItemWidth(item_width);
        changed |= ImGui::DragFloat("##axis", &value[i], speed, 0.f, 0.f, "%.3f");

        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();
        ImGui::GetWindowDrawList()->AddRectFilled(
            min, ImVec2(min.x + 3.f, max.y),
            axis_colors[i], style.FrameRounding, ImDrawFlags_RoundCornersLeft);

        ImGui::PopID();
    }

    ImGui::PopID();
    return changed;
}

SandboxLayer::SandboxLayer() : Weave::Layer("SandboxLayer") { }

void SandboxLayer::on_attach() {
    this->vertex_array.reset(Weave::VertexArray::create());

    // aPos & aColor
    // float vertices[7 * 3] = {
    //     -0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.2f, 1.f,
    //      0.5f, -0.5f, 0.0f, 0.2f, 0.8f, 0.2f, 1.f,
    //      0.0f,  0.5f, 0.0f, 0.2f, 0.2f, 0.8f, 1.f
    // };
    // aPos and aUV
    float vertices[5 * 4] = {
        -0.5f, -0.5f, 0.f, 0.f, 0.f,
         0.5f, -0.5f, 0.f, 1.f, 0.f,
         0.5f,  0.5f, 0.f, 1.f, 1.f,
        -0.5f,  0.5f, 0.f, 0.f, 1.f
    };
    this->vertex_buffer.reset(Weave::VertexBuffer::create(vertices, sizeof(vertices)));

    {
        // Weave::BufferLayout layout = {
        //     { Weave::ShaderDataType::Float3, "aPos" },
        //     { Weave::ShaderDataType::Float4, "aColor" },
        // };
        Weave::BufferLayout layout = {
            { Weave::ShaderDataType::Float3, "aPos" },
            { Weave::ShaderDataType::Float2, "aUV" }
        };

        this->vertex_buffer->set_layout(layout);
    }

    this->vertex_array->add_vertex_buffer(this->vertex_buffer);

    uint32_t indices[6] {
        0, 1, 2, 2, 3, 0
    };
    this->index_buffer.reset(Weave::IndexBuffer::create(indices, 6));

    this->vertex_array->set_index_buffer(this->index_buffer);

    this->shader.reset(Weave::Shader::create(std::filesystem::path(ASSETS_DIR) / "shaders" / "texture_shader_vs.glsl", std::filesystem::path(ASSETS_DIR) / "shaders" / "texture_shader_fs.glsl"));

    this->texture.reset(Weave::Texture2D::create(std::filesystem::path(ASSETS_DIR) / "textures" / "missing_texture.png", { .magnification_filtering_behaviour = Weave::TextureFilteringBehaviour::Nearest }));
    this->alpha_texture.reset(Weave::Texture2D::create(std::filesystem::path(ASSETS_DIR) / "textures" / "awesome_face.png"));

    this->shader->bind();
    this->shader->set_int("uTexture", 0);

    this->camera.set_position({0.f, 0.f, 1.f});
}

void SandboxLayer::on_detach() { }

void SandboxLayer::on_update(const Weave::Timestep& delta) {
    if (Weave::Input::is_key_pressed(WV_KEY_W)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x, pos.y, pos.z - 1 * delta});
    }
    if (Weave::Input::is_key_pressed(WV_KEY_A)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x - 1 * delta, pos.y, pos.z});
    }
    if (Weave::Input::is_key_pressed(WV_KEY_S)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x, pos.y, pos.z + 1 * delta});
    }
    if (Weave::Input::is_key_pressed(WV_KEY_D)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x + 1 * delta, pos.y, pos.z});
    }
    if (Weave::Input::is_key_pressed(WV_KEY_SPACE)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x, pos.y + 1 * delta, pos.z});
    }
    if (Weave::Input::is_key_pressed(WV_KEY_LEFT_SHIFT) || Weave::Input::is_key_pressed(WV_KEY_RIGHT_SHIFT)) {
        const glm::vec3& pos = this->camera.get_position();
        this->camera.set_position({pos.x, pos.y - 1 * delta, pos.z});
    }

    Weave::Renderer::clear(this->clear_color);

    Weave::Renderer::begin_scene(this->camera);

    this->texture->bind();
    Weave::Renderer::submit(this->vertex_array, this->shader, this->transform);

    this->alpha_texture->bind();
    Weave::Renderer::submit(this->vertex_array, this->shader, this->transform);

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

    ImGui::Begin("Weave", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("Version: %s", WEAVE_VERSION_FULL);
    ImGui::End();

    ImGui::Begin("Renderer", nullptr, ImGuiWindowFlags_NoResize);
    ImGui::Text("API: %s", Weave::RendererAPI::api_to_string(Weave::RendererAPI::get_api()).c_str());
    ImGui::Text("Version: %s", glGetString(GL_VERSION));
    ImGui::Text("Vendor: %s", glGetString(GL_VENDOR));
    ImGui::Text("Device: %s", glGetString(GL_RENDERER));
    ImGui::End();

    ImGui::Begin("Camera");
    glm::vec3 position = this->camera.get_position();
    if (drag_vec3("Position", position, 0.01f)) {
        this->camera.set_position(position);
    }

    glm::vec3 rotation = this->camera.get_rotation();
    if (drag_vec3("Rotation", rotation, 0.1f)) {
        this->camera.set_rotation(rotation);
    }

    static constexpr const char* projection_types[] = {"Perspective", "Orthographic"};
    int current_projection = static_cast<int>(this->camera.get_projection_type());
    if (ImGui::Combo("Projection", &current_projection, projection_types, IM_ARRAYSIZE(projection_types))) {
        this->camera.set_projection_type(static_cast<Weave::Camera::ProjectionType>(current_projection));
    }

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

    ImGui::Begin("Translate");
    if (drag_vec3("Position", this->position, 0.01f)) {
        this->transform = glm::translate(glm::mat4(1.f), this->position) * glm::mat4_cast(glm::quat(glm::radians(this->rotation))) * glm::scale(glm::mat4(1.f), this->scale);
    }
    if (drag_vec3("Rotation", this->rotation, 0.1f)) {
        this->transform = glm::translate(glm::mat4(1.f), this->position) * glm::mat4_cast(glm::quat(glm::radians(this->rotation))) * glm::scale(glm::mat4(1.f), this->scale);
    }
    if (drag_vec3("Scale", this->scale, 0.01f)) {
        this->transform = glm::translate(glm::mat4(1.f), this->position) * glm::mat4_cast(glm::quat(glm::radians(this->rotation))) * glm::scale(glm::mat4(1.f), this->scale);
    }
    ImGui::End();

    ImGui::Begin("Rendering settings");
    ImGui::ColorPicker3("Clear color", (float*)&this->clear_color, ImGuiColorEditFlags_PickerHueWheel);
    ImGui::Separator();
    if (ImGui::Checkbox("Draw wireframe", &this->draw_wireframe)) {
        glPolygonMode(GL_FRONT_AND_BACK, this->draw_wireframe ? GL_LINE : GL_FILL);
    }
    ImGui::End();
}
