#include "weave/platform/opengl/opengl_texture.h"

#include "weave/core/log.h"

#include "glad/glad.h"

#include "stb_image.h"

namespace Weave::OpenGL {
    static GLint gl_wrapping_type(TextureWrappingBehaviour wrapping_behaviour) {
        switch (wrapping_behaviour) {
            case TextureWrappingBehaviour::Repeat:
                return GL_REPEAT;
            case TextureWrappingBehaviour::MirroredRepeat:
                return GL_MIRRORED_REPEAT;
            case TextureWrappingBehaviour::ClampToEdge:
                return GL_CLAMP_TO_EDGE;
            case TextureWrappingBehaviour::ClampToBorder:
                return GL_CLAMP_TO_BORDER;
            default:
                return 0;
        }
    }

    static GLint gl_filtering_type(TextureFilteringBehaviour filtering_behaviour) {
        switch (filtering_behaviour) {
            case TextureFilteringBehaviour::Linear:
                return GL_LINEAR;
            case TextureFilteringBehaviour::Nearest:
                return GL_NEAREST;
            default:
                return 0;
        }
    }

    Texture2D::Texture2D(const std::filesystem::path &path, const TextureSpecification& spec) {
        if (!std::filesystem::exists(path)) {
            WEAVE_LOG_CORE_ERROR_TAG("Texture", "Failed to load texture file '{}' (file does not exist)", path.generic_string());
            return;
        }
        this->path = path;

        int width, height, channels;
        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load(path.generic_string().c_str(), &width, &height, &channels, 0);
        if (data == nullptr) {
            WEAVE_LOG_CORE_ERROR_TAG("Texture", "Failed to load texture file '{}' (failed to load texture data)", path.generic_string());
            return;
        }
        this->width = width;
        this->height = height;

        GLint internal_format = 0;
        GLenum data_format = 0;
        switch (channels) {
            case 3:
                internal_format = GL_RGB8;
                data_format = GL_RGB;
                break;
            case 4:
                internal_format = GL_RGBA8;
                data_format = GL_RGBA;
                break;
            default:
                WEAVE_LOG_CORE_ERROR_TAG("Texture", "Invalid format in texture file '{}' ({} channels)", path.generic_string(), channels);
                return;
        }

        glGenTextures(1, &this->id);
        glBindTexture(GL_TEXTURE_2D, this->id);

        WEAVE_LOG_CORE_TRACE("{} {}", path.generic_string(), (uint8_t)spec.magnification_filtering_behaviour);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gl_wrapping_type(spec.horizontal_wrapping_behaviour));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gl_wrapping_type(spec.vertical_wrapping_behaviour));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, gl_filtering_type(spec.minification_filtering_behaviour));
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, gl_filtering_type(spec.magnification_filtering_behaviour));

        glTexImage2D(GL_TEXTURE_2D, 0, internal_format, width, height, 0, data_format, GL_UNSIGNED_BYTE, data);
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
