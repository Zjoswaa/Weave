#ifndef WEAVE_RENDERER_API_H
#define WEAVE_RENDERER_API_H

#include "weave/renderer/vertex_array.h"

#include "glm/glm.hpp"

namespace Weave {
    class RendererAPI {
    public:
        enum class API {
            None = 0,
            OpenGL = 1
        };

        static std::string api_to_string(const API& api) {
            switch (api) {
                case API::None:
                    return "None";
                case API::OpenGL:
                    return "OpenGL";
                default:
                    return "Unknown";
            }
        }

    public:
        virtual ~RendererAPI() = default;

        inline static API get_api() { return api; }

        virtual void clear(const glm::vec4& color) = 0;
        virtual void draw_indexed(const std::shared_ptr<VertexArray>& vertex_array) = 0;

        static RendererAPI* create();

    private:
        static API api;
    };
}

#endif
