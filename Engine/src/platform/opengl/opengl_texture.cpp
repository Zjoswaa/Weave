#include "weave/platform/opengl/opengl_texture.h"

#include "weave/core/log.h"

#include "glad/glad.h"

#include "stb_image.h"

namespace Weave::OpenGL {
    Texture2D::Texture2D(const std::filesystem::path &path) {
        this->path = path;

        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load(path.c_str(), &width, &height, &channels, 0);
        if (data == nullptr) {
            WEAVE_LOG_CORE_ERROR_TAG("Texture", "Failed to load texture file '{}'", path.generic_string());
            return;
        }
        this->width = width;
        this->height = height;

        glGenTextures(1, &this->id);
        glBindTexture(GL_TEXTURE_2D, this->id);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        // glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
    }

    Texture2D::~Texture2D() {
        glDeleteTextures(1, &this->id);
    }

    uint32_t Texture2D::get_width() const {
        return this->width;
    }

    uint32_t Texture2D::get_height() const {
        return this->height;
    }

    void Texture2D::bind() const {
        glBindTexture(GL_TEXTURE_2D, this->id);
    }
}
