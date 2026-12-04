#include <weave.h>

#include "sandbox_layer.h"

class Sandbox : public Weave::Application {
public:
    Sandbox(const Weave::ApplicationSpecification& spec) : Application(spec) {
        WEAVE_LOG_INFO_TAG("Sandbox", "Sandbox()::Sandbox()");

        std::unique_ptr<SandboxLayer> sandbox = std::make_unique<SandboxLayer>();
        this->sandbox_layer = sandbox.get();
        push_layer(std::move(sandbox));

        // push_layer(std::make_unique<SandboxLayer>());

        // WEAVE_LOG_TRACE("Trace");
        // WEAVE_LOG_DEBUG("Debug");
        // WEAVE_LOG_INFO("Info");
        // WEAVE_LOG_WARN("Warn");
        // WEAVE_LOG_ERROR("Error");
        // WEAVE_LOG_CRITICAL("Critical");

        // WEAVE_LOG_TRACE_TAG("Core", "Trace");
        // WEAVE_LOG_DEBUG_TAG("Core", "Debug");
        // WEAVE_LOG_INFO_TAG("Core", "Info");
        // WEAVE_LOG_WARN_TAG("Core", "Warn");
        // WEAVE_LOG_ERROR_TAG("Core", "Error");
        // WEAVE_LOG_CRITICAL_TAG("Core", "Critical");

        // WEAVE_LOG_CORE_TRACE("Trace");
        // WEAVE_LOG_CORE_DEBUG("Debug");
        // WEAVE_LOG_CORE_INFO("Info");
        // WEAVE_LOG_CORE_WARN("Warn");
        // WEAVE_LOG_CORE_ERROR("Error");
        // WEAVE_LOG_CORE_CRITICAL("Critical");

        // WEAVE_LOG_CORE_TRACE_TAG("Core", "Trace");
        // WEAVE_LOG_CORE_DEBUG_TAG("Core", "Debug");
        // WEAVE_LOG_CORE_INFO_TAG("Core", "Info");
        // WEAVE_LOG_CORE_WARN_TAG("Core", "Warn");
        // WEAVE_LOG_CORE_ERROR_TAG("Core", "Error");
        // WEAVE_LOG_CORE_CRITICAL_TAG("Core", "Critical");

        // Weave::KeyPressEvent event(WV_KEY_W, 1);
        // WEAVE_LOG_INFO("{}", event.to_string());
    }

    ~Sandbox() override {
        WEAVE_LOG_INFO_TAG("Sandbox", "Sandbox()::~Sandbox()");
        this->sandbox_layer = nullptr;
    }

private:
    SandboxLayer* sandbox_layer;
};

std::unique_ptr<Weave::Application> Weave::create_application(int argc, char** argv) {
    ApplicationSpecification spec;
    spec.window_resizable = true;

    return std::make_unique<Sandbox>(spec);
}
