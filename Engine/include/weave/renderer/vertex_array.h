#ifndef WEAVE_VERTEX_ARRAY_H
#define WEAVE_VERTEX_ARRAY_H

#include "weave/PCH.h"
#include "weave/renderer/index_buffer.h"
#include "weave/renderer/vertex_buffer.h"

namespace Weave {
    class VertexArray {
    public:
        virtual ~VertexArray() = default;

        virtual void bind() const = 0;
        virtual void unbind() const  = 0;

        virtual void add_vertex_buffer(const std::shared_ptr<VertexBuffer>& vertex_buffer) = 0;
        virtual void set_index_buffer(const std::shared_ptr<IndexBuffer>& index_buffer) = 0;

        [[nodiscard]] virtual const std::vector<std::shared_ptr<VertexBuffer>>& get_vertex_buffers() const = 0;
        [[nodiscard]] virtual const std::shared_ptr<IndexBuffer>& get_index_buffer() const = 0;

        static VertexArray* create();
    };
}

#endif
