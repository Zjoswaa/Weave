#ifndef WEAVE_LAYER_STACK_H
#define WEAVE_LAYER_STACK_H

#include "weave/PCH.h"
#include "weave/core/layer.h"

namespace Weave {
    class LayerStack {
    public:
        LayerStack() = default;
        ~LayerStack() = default;

        LayerStack(const LayerStack&) = delete;
        LayerStack& operator=(const LayerStack&) = delete;

        Layer* push(std::unique_ptr<Layer> layer);
        Layer* push_overlay(std::unique_ptr<Layer> layer);
        std::unique_ptr<Layer> pop(Layer* layer);
        std::unique_ptr<Layer> pop_overlay(Layer* layer);

        void clear();

        std::vector<std::unique_ptr<Layer>>::iterator begin() { return layers.begin(); }
        std::vector<std::unique_ptr<Layer>>::iterator end() { return layers.end(); }
        // std::vector<Layer*>::reverse_iterator rbegin() { return layers.rbegin(); }
        // std::vector<Layer*>::reverse_iterator rend() { return layers.rend(); }

    private:
        std::vector<std::unique_ptr<Layer>> layers;
        uint32_t insert_index = 0;
    };
}

#endif
