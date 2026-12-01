#ifndef WEAVE_CAMERA_H
#define WEAVE_CAMERA_H

#include "glm/glm.hpp"

#include <cstdint>

namespace Weave {
    class Camera {
    public:
        enum class ProjectionType {
            Perspective = 0,
            Orthographic = 1
        };

        Camera();

        void set_viewport_size(uint32_t width, uint32_t height);

        [[nodiscard]] ProjectionType get_projection_type() const {
            return this->projection_type;
        }
        void set_projection_type(ProjectionType projection_type);

        void set_perspective(float fov, float near_clip, float far_clip);
        [[nodiscard]] float get_perspective_fov() const {
            return this->perspective_data.fov;
        }
        void set_perspective_fov(float fov) {
            this->perspective_data.fov = fov;
            this->recalculate_projection();
        }

        void set_orthographic(float size, float near_clip, float far_clip);
        [[nodiscard]] float get_orthographic_size() const {
            return this->orthographic_data.size;
        }
        void set_orthographic_size(const float size) {
            this->orthographic_data.size = size;
            this->recalculate_projection();
        }

        [[nodiscard]] const glm::vec3& get_position() const { return this->position; }
        void set_position(const glm::vec3& position) {
            this->position = position;
            this->recalculate_view();
        }

        [[nodiscard]] const glm::vec3& get_rotation() const { return this->rotation; }
        void set_rotation(const glm::vec3& rotation) {
            this->rotation = rotation;
            this->recalculate_view();
        }

        [[nodiscard]] const glm::mat4& get_projection_matrix() const {
            return this->projection_matrix;
        }
        [[nodiscard]] const glm::mat4& get_view_matrix() const {
            return this->view_matrix;
        }
        [[nodiscard]] glm::mat4 get_view_projection_matrix() const {
            return this->projection_matrix * this->view_matrix;
        }

    private:
        void recalculate_projection();
        void recalculate_view();

    private:
        ProjectionType projection_type = ProjectionType::Perspective;
        float aspect_ratio = 16.f / 9.f;

        glm::mat4 projection_matrix { 1.0f };
        glm::mat4 view_matrix { 1.0f };

        glm::vec3 position { 0.0f, 0.0f, 0.0f };
        glm::vec3 rotation { 0.f };

        struct PerspectiveData {
            float fov = 90.f;
            float near_clip = 0.01f;
            float far_clip = 1000.f;
        };
        PerspectiveData perspective_data;

        struct OrthographicData {
            float size = 5.f;
            float near_clip = -10.f;
            float far_clip = 10.f;
        };
        OrthographicData orthographic_data;
    };
}

#endif
