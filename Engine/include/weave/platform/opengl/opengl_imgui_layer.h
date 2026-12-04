#ifndef WEAVE_OPENGL_IMGUI_LAYER_H
#define WEAVE_OPENGL_IMGUI_LAYER_H
#ifdef WEAVE_HAS_OPENGL

#include "weave/imgui/imgui_layer.h"

namespace Weave::OpenGL {
    class ImGuiLayer : public Weave::ImGuiLayer {
    public:
        ImGuiLayer();
        ~ImGuiLayer() override = default;

        void on_attach() override;
        void on_detach() override;
        void on_event(Weave::Event &event) override;

        void begin() override;
        void end() override;

    private:
        float time = 0.f;
    };
}

#endif // WEAVE_HAS_OPENGL
#endif // WEAVE_OPENGL_IMGUI_LAYER_H
