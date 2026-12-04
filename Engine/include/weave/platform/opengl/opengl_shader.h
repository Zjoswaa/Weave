#ifndef WEAVE_OPENGL_SHADER_H
#define WEAVE_OPENGL_SHADER_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/renderer/shader.h"

#include "glm/glm.hpp"

#include <string>
#include <filesystem>

namespace Weave::OpenGL {
    class Shader : public Weave::Shader {
    public:
        Shader(const std::filesystem::path& vertex_shader_path, const std::filesystem::path& fragment_shader_path);
        ~Shader() override;

        void bind() const override;
        void unbind() const override;

        void set_mat4(const std::string& name, const glm::mat4& value) override;
        void set_int(const std::string &name, const int32_t &value) override;

    private:
        uint32_t id;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif //WEAVE_OPENGL_SHADER_H
