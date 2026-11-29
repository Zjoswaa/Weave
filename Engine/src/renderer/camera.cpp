#include "weave/renderer/camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace Weave {
    Camera::Camera() {
        this->recalculate_projection();
        this->recalculate_view();
    }


    void Camera::set_viewport_size(uint32_t width, uint32_t height) {
        if (width == 0 || height == 0) {
            return;
        }

        this->aspect_ratio = static_cast<float>(width) / static_cast<float>(height);
        this->recalculate_projection();
    }

    void Camera::set_projection_type(const ProjectionType projection_type) {
        this->projection_type = projection_type;
        recalculate_projection();
    }

    void Camera::set_perspective(float vertical_fov, float near_clip, float far_clip) {
        this->perspective_data.fov = vertical_fov;
        this->perspective_data.near_clip = near_clip;
        this->perspective_data.far_clip = far_clip;
        this->recalculate_projection();
    }

    void Camera::set_orthographic(float size, float near_clip, float far_clip) {
        this->orthographic_data.size = size;
        this->orthographic_data.near_clip = near_clip;
        this->orthographic_data.far_clip = far_clip;
        recalculate_projection();
    }

    void Camera::recalculate_projection() {
        if (this->projection_type == ProjectionType::Perspective) {
            this->projection_matrix = glm::perspective(glm::radians(this->perspective_data.fov), this->aspect_ratio, this->perspective_data.near_clip, this->perspective_data.far_clip);
        } else {
            const float left = -this->orthographic_data.size * this->aspect_ratio * 0.5f;
            const float right = this->orthographic_data.size * this->aspect_ratio * 0.5f;
            const float bottom = -this->orthographic_data.size * 0.5f;
            const float top = this->orthographic_data.size * 0.5f;

            this->projection_matrix = glm::ortho(left, right, bottom, top, this->orthographic_data.near_clip, this->orthographic_data.far_clip);
        }
    }

    void Camera::recalculate_view() {
        const glm::quat orientation = glm::quat(glm::radians(this->rotation));
        const glm::mat4 transform = glm::translate(glm::mat4(1.0f), this->position) * glm::mat4_cast(orientation);

        this->view_matrix = glm::inverse(transform);
    }
}
