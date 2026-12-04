#ifndef WEAVE_SHADER_H
#define WEAVE_SHADER_H

#include "glm/glm.hpp"

#include <filesystem>

namespace Weave {
    class Shader {
    public:
        // Shader(const std::filesystem::path& vertex_shader_path, const std::filesystem::path fragment_shader_path);
        virtual ~Shader() = default;

        virtual void bind() const = 0;
        virtual void unbind() const = 0;

        virtual void set_mat4(const std::string& name, const glm::mat4& value) = 0;
        virtual void set_int(const std::string& name, const int32_t& value) = 0;

        static Shader* create(const std::filesystem::path& vertex_shader_path, const std::filesystem::path& fragment_shader_path);
    };
}

#endif
