#ifdef WEAVE_HAS_OPENGL

#include "weave/core/log.h"
#include "weave/platform/opengl/opengl_vertex_array.h"
#include "weave/renderer/buffer_element.h"
#include "weave/renderer/buffer_layout.h"

#include "glad/glad.h"

namespace Weave::OpenGL {
    VertexArray::VertexArray() {
        glGenVertexArrays(1, &this->id);
    }

    VertexArray::~VertexArray() {
        glDeleteVertexArrays(1, &this->id);
    }

    void VertexArray::bind() const {
        glBindVertexArray(this->id);
    }

    void VertexArray::unbind() const {
        glBindVertexArray(0);
    }

    void VertexArray::add_vertex_buffer(const std::shared_ptr<VertexBuffer>& vertex_buffer) {
        glBindVertexArray(this->id);
        vertex_buffer->bind();

        uint32_t index = 0;
        const Weave::BufferLayout& layout = vertex_buffer->get_layout();

        if (layout.get_elements().empty()) {
            WEAVE_LOG_CORE_CRITICAL("Vertex buffer has no layout");
            return;
        }

        for (const Weave::BufferElement& element : layout) {
            glEnableVertexAttribArray(index);
            glVertexAttribPointer(index, static_cast<GLint>(element.get_component_count()), element.get_opengl_type(), element.normalized ? GL_TRUE : GL_FALSE, static_cast<GLsizei>(layout.get_stride()), reinterpret_cast<const void*>(element.offset));
            index++;
        }

        this->vertex_buffers.push_back(vertex_buffer);
    }

    void VertexArray::set_index_buffer(const std::shared_ptr<IndexBuffer>& index_buffer) {
        glBindVertexArray(this->id);
        index_buffer->bind();

        this->index_buffer = index_buffer;
    }
}

#endif // WEAVE_HAS_OPENGL
