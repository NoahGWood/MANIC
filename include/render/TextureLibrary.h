#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include <bgfx/bgfx.h>
namespace MANIC
{
    struct Texture{
        std::string name;
        bgfx::TextureHandle handle = BGFX_INVALID_HANDLE;
        bgfx::TextureFormat::Enum format=bgfx::TextureFormat::Count;
        uint16_t width=0, height=0;
        uint8_t flags=0;
        uint8_t mip=0;
        uint8_t bpp=0;

        bool isValid() const {
            return bgfx::isValid(handle);
        }
        bool operator==(Texture& other) const {
            return handle.idx == other.handle.idx;
        }
    };

    class TextureLibrary
    {
        public:
            std::shared_ptr<Texture> Get(const std::string& name) const;
            void Destroy(const std::string& name);
            void Destroy(std::shared_ptr<Texture> tex) { return Destroy(tex->name); }
            void Shutdown();
            std::shared_ptr<Texture> Load(const std::string &name,
                const void *data,
                uint16_t w,
                uint16_t h,
                bgfx::TextureFormat::Enum fmt);
            void Update(const std::string& name,
                const void *data,
                uint16_t x = 0,
                uint16_t y = 0,
                uint16_t w = 0,
                uint16_t h = 0,
                uint16_t layer = 0,
                uint8_t mip = 0,
                uint16_t pitch = UINT16_MAX);
        private:
            std::unordered_map<std::string, std::shared_ptr<Texture>> m_Textures;
    };
    
} // namespace MANIC
