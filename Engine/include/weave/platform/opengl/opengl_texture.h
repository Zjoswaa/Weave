#ifndef WEAVE_OPENGL_SHADER_H
#define WEAVE_OPENGL_SHADER_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/renderer/texture.h"

#include <cstdint>
#include <filesystem>

namespace Weave::OpenGL {
    class Texture2D : public Weave::Texture2D {
    public:
        Texture2D(const std::filesystem::path &path, const TextureSpecification& spec);
        ~Texture2D() override;

        [[nodiscard]] uint32_t get_width() const override;
        [[nodiscard]] uint32_t get_height() const override;

        void bind() const override;

    private:
        uint32_t id;
        std::filesystem::path path;
        uint32_t width;
        uint32_t height;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif // WEAVE_OPENGL_SHADER_H
