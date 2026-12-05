#ifndef WEAVE_TEXTURE_H
#define WEAVE_TEXTURE_H

#include <cstdint>
#include <filesystem>

namespace Weave {
    enum class TextureWrappingBehaviour : uint8_t {
        Repeat = 0,
        MirroredRepeat,
        ClampToEdge,
        ClampToBorder
    };

    enum class TextureFilteringBehaviour : uint8_t {
        Linear = 0,
        Nearest
    };

    struct TextureSpecification {
        TextureWrappingBehaviour horizontal_wrapping_behaviour = TextureWrappingBehaviour::Repeat;
        TextureWrappingBehaviour vertical_wrapping_behaviour = TextureWrappingBehaviour::Repeat;
        TextureFilteringBehaviour minification_filtering_behaviour = TextureFilteringBehaviour::Linear;
        TextureFilteringBehaviour magnification_filtering_behaviour = TextureFilteringBehaviour::Linear;
    };

    class Texture {
    public:
        virtual ~Texture() = default;

        [[nodiscard]] virtual uint32_t get_width() const = 0;
        [[nodiscard]] virtual uint32_t get_height() const = 0;

        virtual void bind() const = 0;
    };

    class Texture2D : public Texture {
    public:
        static Texture2D* create(const std::filesystem::path& path, const TextureSpecification& spec = {});
    };
}

#endif
