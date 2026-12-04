#ifndef WEAVE_TEXTURE_H
#define WEAVE_TEXTURE_H

#include <cstdint>
#include <filesystem>

namespace Weave {
    class Texture {
    public:
        virtual ~Texture() = default;

        [[nodiscard]] virtual uint32_t get_width() const = 0;
        [[nodiscard]] virtual uint32_t get_height() const = 0;

        virtual void bind() const = 0;
    };

    class Texture2D : public Texture {
    public:
        static Texture2D* create(const std::filesystem::path& path);
    };
}

#endif
