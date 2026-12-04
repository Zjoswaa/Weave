#ifdef WEAVE_HAS_OPENGL

#include "weave/PCH.h"
#include "weave/core/log.h"
#include "weave/platform/opengl/opengl_shader.h"

#include "glad/glad.h"
#include "glm/gtc/type_ptr.hpp"

namespace Weave::OpenGL {
    Shader::Shader(const std::filesystem::path &vertex_shader_path, const std::filesystem::path &fragment_shader_path) {
    	// === Vertex Shader ===
    	std::ifstream vertex_shader_file(vertex_shader_path);
    	if (!vertex_shader_file.is_open()) {
			WEAVE_LOG_CORE_ERROR_TAG("Shader", "Could not open file '{}'", vertex_shader_path.generic_string());
    		return;
    	}

    	std::string vertex_shader_source;
    	vertex_shader_file.seekg(0, std::ios::end);
    	vertex_shader_source.reserve(vertex_shader_file.tellg());
    	vertex_shader_file.seekg(0, std::ios::beg);
    	vertex_shader_source.assign((std::istreambuf_iterator<char>(vertex_shader_file)), std::istreambuf_iterator<char>());

    	// == Fragment Shader ===
    	std::ifstream fragment_shader_file(fragment_shader_path);
    	if (!fragment_shader_file.is_open()) {
    		WEAVE_LOG_CORE_ERROR_TAG("Shader", "Could not open file '{}'", vertex_shader_path.generic_string());
    		return;
    	}

    	std::string fragment_shader_source;
    	fragment_shader_file.seekg(0, std::ios::end);
    	fragment_shader_source.reserve(fragment_shader_file.tellg());
    	fragment_shader_file.seekg(0, std::ios::beg);
    	fragment_shader_source.assign((std::istreambuf_iterator<char>(fragment_shader_file)), std::istreambuf_iterator<char>());

		// Create an empty vertex shader handle
		GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);

		// Send the vertex shader source code to GL
		// Note that std::string's .c_str is NULL character terminated.
		const GLchar *source = (const GLchar *)vertex_shader_source.c_str();
		glShaderSource(vertex_shader, 1, &source, 0);

		// Compile the vertex shader
		glCompileShader(vertex_shader);

		GLint is_compiled = 0;
		glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &is_compiled);
		if(is_compiled == GL_FALSE) {
			GLint max_length = 0;
			glGetShaderiv(vertex_shader, GL_INFO_LOG_LENGTH, &max_length);

			// The maxLength includes the NULL character
			std::vector<GLchar> info_log(max_length);
			glGetShaderInfoLog(vertex_shader, max_length, &max_length, &info_log[0]);

			// We don't need the shader anymore.
			glDeleteShader(vertex_shader);

			WEAVE_LOG_CORE_ERROR_TAG("Shader", "Failed to compile vertex shader '{}'", vertex_shader_path.generic_string());
			WEAVE_LOG_CORE_ERROR_TAG("Shader", "{}", info_log.data());

			return;
		}

		// Create an empty fragment shader handle
		GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);

		// Send the fragment shader source code to GL
		// Note that std::string's .c_str is NULL character terminated.
		source = (const GLchar *)fragment_shader_source.c_str();
		glShaderSource(fragment_shader, 1, &source, 0);

		// Compile the fragment shader
		glCompileShader(fragment_shader);

		glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &is_compiled);
		if (is_compiled == GL_FALSE) {
			GLint max_length = 0;
			glGetShaderiv(fragment_shader, GL_INFO_LOG_LENGTH, &max_length);

			// The maxLength includes the NULL character
			std::vector<GLchar> info_log(max_length);
			glGetShaderInfoLog(fragment_shader, max_length, &max_length, &info_log[0]);

			// We don't need the shader anymore.
			glDeleteShader(fragment_shader);
			glDeleteShader(vertex_shader);

			WEAVE_LOG_CORE_ERROR_TAG("Shader", "Failed to compile fragment shader '{}'", fragment_shader_path.generic_string());
			WEAVE_LOG_CORE_ERROR_TAG("Shader", "{}", info_log.data());

			return;
		}

		// Vertex and fragment shaders are successfully compiled.
		// Now time to link them together into a program.
		// Get a program object.
		this->id = glCreateProgram();

		// Attach our shaders to our program
		glAttachShader(this->id, vertex_shader);
		glAttachShader(this->id, fragment_shader);

		// Link our program
		glLinkProgram(this->id);

		// Note the different functions here: glGetProgram* instead of glGetShader*.
		GLint is_linked = 0;
		glGetProgramiv(this->id, GL_LINK_STATUS, (int *)&is_linked);
		if (is_linked == GL_FALSE) {
			GLint max_length = 0;
			glGetProgramiv(this->id, GL_INFO_LOG_LENGTH, &max_length);

			// The maxLength includes the NULL character
			std::vector<GLchar> info_log(max_length);
			glGetProgramInfoLog(this->id, max_length, &max_length, &info_log[0]);

			glDeleteProgram(this->id);
			glDeleteShader(vertex_shader);
			glDeleteShader(fragment_shader);

			WEAVE_LOG_CORE_ERROR_TAG("Shader", "Failed to link shader program '{}' '{}'", vertex_shader_path.generic_string(), fragment_shader_path.generic_string());
			WEAVE_LOG_CORE_ERROR_TAG("Shader", "{}", info_log.data());

			return;
		}

		// Always detach shaders after a successful link.
		glDetachShader(this->id, vertex_shader);
		glDetachShader(this->id, fragment_shader);
    }

	Shader::~Shader() {
	    glDeleteProgram(this->id);
    }

	void Shader::bind() const {
		glUseProgram(this->id);
	}

	void Shader::unbind() const {
		glUseProgram(0);
	}

	void Shader::set_mat4(const std::string& name, const glm::mat4& value) {
    	const GLint location = glGetUniformLocation(this->id, name.c_str());
    	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
    }

	void Shader::set_int(const std::string &name, const int32_t &value) {
    	const GLint location = glGetUniformLocation(this->id, name.c_str());
    	glUniform1i(location, value);
	}
}

#endif // WEAVE_HAS_OPENGL
