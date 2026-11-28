#ifndef WEAVE_OPENGL_VERTEX_ARRAY_H
#define WEAVE_OPENGL_VERTEX_ARRAY_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/PCH.h"
#include "weave/renderer/index_buffer.h"
#include "weave/renderer/vertex_array.h"
#include "weave/renderer/vertex_buffer.h"

namespace Weave::OpenGL {
    class VertexArray : public Weave::VertexArray {
    public:
        VertexArray();
        ~VertexArray() override;

        void bind() const override;
        void unbind() const override;

        void add_vertex_buffer(const std::shared_ptr<VertexBuffer>& vertex_buffer) override;
        void set_index_buffer(const std::shared_ptr<IndexBuffer>& index_buffer) override;

        [[nodiscard]] const std::vector<std::shared_ptr<VertexBuffer>>& get_vertex_buffers() const override { return this->vertex_buffers; }
        [[nodiscard]] const std::shared_ptr<IndexBuffer>& get_index_buffer() const override { return this->index_buffer; }

    private:
        uint32_t id;
        std::vector<std::shared_ptr<VertexBuffer>> vertex_buffers;
        std::shared_ptr<IndexBuffer> index_buffer;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif // #define WEAVE_OPENGL_VERTEX_ARRAY_H
