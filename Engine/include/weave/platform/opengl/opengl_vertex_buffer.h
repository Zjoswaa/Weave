#ifndef WEAVE_OPENGL_VERTEX_BUFFER_H
#define WEAVE_OPENGL_VERTEX_BUFFER_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/PCH.h"
#include "weave/renderer/vertex_buffer.h"

namespace Weave::OpenGL {
    class VertexBuffer : public Weave::VertexBuffer {
    public:
        VertexBuffer(float* vertices, uint32_t size);
        ~VertexBuffer() override;

        void bind() const override;
        void unbind() const override;

        void set_layout(const Weave::BufferLayout& layout) override {
            this->layout = layout;
        }

        [[nodiscard]] const Weave::BufferLayout& get_layout() const override {
            return this->layout;
        }

    private:
        uint32_t id;
        BufferLayout layout;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif // WEAVE_OPENGL_VERTEX_BUFFER_H
