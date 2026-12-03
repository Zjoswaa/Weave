#include "weave/PCH.h"
#include "weave/core/layer_stack.h"

namespace Weave {
    Layer* LayerStack::push(std::unique_ptr<Layer> layer) {
        Layer* raw = layer.get();
        layers.insert(layers.begin() + insert_index, std::move(layer));
        ++insert_index;
        return raw;
    }

    Layer* LayerStack::push_overlay(std::unique_ptr<Layer> layer) {
        Layer* raw = layer.get();
        layers.push_back(std::move(layer));
        return raw;
    }

    std::unique_ptr<Layer> LayerStack::pop(Layer* layer) {
        const auto end = layers.begin() + insert_index;
        const auto it = std::find_if(layers.begin(), end,
            [layer](const auto& p) { return p.get() == layer; });

        if (it == end) return nullptr;

        std::unique_ptr<Layer> owned = std::move(*it);
        layers.erase(it);
        --insert_index;
        return owned;
    }

    std::unique_ptr<Layer> LayerStack::pop_overlay(Layer* layer) {
        const auto it = std::find_if(layers.begin() + insert_index, layers.end(),
            [layer](const auto& p) { return p.get() == layer; });

        if (it == layers.end()) return nullptr;

        std::unique_ptr<Layer> owned = std::move(*it);
        layers.erase(it);
        return owned;
    }

    void LayerStack::clear() {
        this->layers.clear();
    }
}
