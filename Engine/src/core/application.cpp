#include "weave/core/application.h"
#include "weave/core/events/framebuffer_resize_event.h"
#include "weave/core/events/window_close_event.h"
#include "weave/core/input.h"
#include "weave/core/log.h"
#include "weave/core/timestep.h"
#include "weave/renderer/renderer.h"

#include <glad/glad.h>

#include "weave/core/timestep.h"

namespace Weave {
    Application* Application::instance = nullptr;

    Application::Application(const ApplicationSpecification& spec) {
        instance = this;

        WEAVE_LOG_CORE_INFO_TAG("Application", "Application::Application()");

        this->spec = spec;

        this->platform = Platform::create();
        if (!this->platform->init()) {
            throw std::runtime_error("Failed to initialize platform");
        }

        WindowSpecification window_spec;
        window_spec.decorated = spec.window_decorated;
        window_spec.fullscreen = spec.window_fullscreen;
        window_spec.resizable = spec.window_resizable;
        window_spec.width = spec.window_width;
        window_spec.height = spec.window_height;

        this->window = Window::create(window_spec);
        this->window->set_event_callback([this](Weave::Event& event) {
            this->on_event(event);
        });
        if (!this->window->init()) {
            throw std::runtime_error("Failed to initialize window");
        }

        if (spec.window_maximized && !spec.window_fullscreen) {
            this->window->maximize();
        } else {
            this->window->center();
        }

        Input::init(*this->window);
        Renderer::init();

        std::unique_ptr<ImGuiLayer> imgui = ImGuiLayer::create();
        this->imgui_layer = imgui.get();
        this->push_overlay(std::move(imgui));
    }

    Application::~Application() {
        WEAVE_LOG_CORE_INFO_TAG("Application", "Application::~Application()");

        for (const auto& layer : layer_stack) {
            layer->on_detach();
        }
        layer_stack.clear();
        this->imgui_layer = nullptr;

        Input::shutdown();
        Renderer::shutdown();
    }

    void Application::run() {
        WEAVE_LOG_CORE_INFO_TAG("Application", "Application::run()");

        this->running = true;

        while(this->running) {
            const float time = this->platform->get_time();
            Timestep timestep = time - this->last_frame_time;
            this->last_frame_time = time;
            // WEAVE_LOG_CORE_TRACE("Delta: {0}s ({1}ms)", timestep.get_seconds(), timestep.get_milliseconds());

            this->window->process_events();

            for (const auto& layer : this->layer_stack) {
                layer->on_update(timestep);
            }

            this->imgui_layer->begin();
            for (const auto&  layer : this->layer_stack) {
                layer->on_imgui_render();
            }
            this->imgui_layer->end();

            this->window->swap_buffers();
        }
    }

    void Application::on_event(Weave::Event &event) {
        WEAVE_LOG_CORE_TRACE_TAG("Event", "{}", event.to_string());

        EventDispatcher dispatcher(event);
        dispatcher.dispatch<FramebufferResizeEvent>([](const FramebufferResizeEvent &e) {
            WEAVE_LOG_CORE_INFO_TAG("Event", "{}", e.to_string());
            glViewport(0, 0, static_cast<GLint>(e.get_width()), static_cast<GLint>(e.get_height()));
            return false;
        });

        dispatcher.dispatch<WindowCloseEvent>([this](const WindowCloseEvent &) {
            WEAVE_LOG_CORE_INFO_TAG("Application", "Exiting application.");
            this->running = false;
            return true;
        });

        for (const auto & it : std::views::reverse(this->layer_stack)) {
            it->on_event(event);
            if (event.handled) {
                break;
            }
        }
    }

    Layer* Application::push_layer(std::unique_ptr<Layer> layer) {
        layer->on_attach();
        return this->layer_stack.push(std::move(layer));
    }

    Layer* Application::push_overlay(std::unique_ptr<Layer> layer) {
        layer->on_attach();
        return this->layer_stack.push_overlay(std::move(layer));
    }

    std::unique_ptr<Layer> Application::pop_layer(Layer* layer) {
        if (auto owned = this->layer_stack.pop(layer)) {
            owned->on_detach();
            return owned;
        }
        return nullptr;
    }

    std::unique_ptr<Layer> Application::pop_overlay(Layer* layer) {
        if (auto owned = this->layer_stack.pop(layer)) {
            owned->on_detach();
            return owned;
        }
        return nullptr;
    }
}
