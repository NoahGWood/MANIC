#include <common/Base.h>
#include <render/TextureLibrary.h>
#include <bimg/bimg.h>

namespace MANIC
{
    std::shared_ptr<Texture> TextureLibrary::Load(
        const std::string &name,
        const void *data,
        uint16_t w,
        uint16_t h,
        bgfx::TextureFormat::Enum fmt)
        {
            auto it = m_Textures.find(name);
            if(it != m_Textures.end()) {
                CORE_INFO("Texture: {} already exists. Returning existing texture.", name);
                return it->second;
            }

            std::shared_ptr<Texture> tex = std::make_shared<Texture>();
            tex->name = name;
            tex->width = w;
            tex->height = h;
            tex->format = fmt;
            tex->bpp = static_cast<uint8_t>(bimg::getBitsPerPixel(static_cast<bimg::TextureFormat::Enum>(fmt)) / 8);
            const bgfx::Memory* mem = bgfx::copy(data, w * h * tex->bpp);
            tex->handle = bgfx::createTexture2D(w, h, false, 1, fmt, 0, mem);
            
            m_Textures[name] = tex;
            return tex;
        }

        std::shared_ptr<Texture> TextureLibrary::Get(const std::string& name) const {
            auto it = m_Textures.find(name);
            return (it != m_Textures.end() && it->second->isValid()) ? it->second : nullptr;
        }
            
        void TextureLibrary::Destroy(const std::string& name){
            auto it = m_Textures.find(name);
            if(it != m_Textures.end()){
                if(it->second->isValid()){
                    bgfx::destroy(it->second->handle);
                }
                m_Textures.erase(it);
            }
        }
        void TextureLibrary::Update(const std::string& name,
            const void *data,
            uint16_t x,
            uint16_t y,
            uint16_t w,
            uint16_t h,
            uint16_t layer,
            uint8_t mip,
            uint16_t pitch){
                auto it = m_Textures.find(name);
                if(it == m_Textures.end()) return;
                auto tex = it->second;
                if(!tex || !tex->isValid()) return;
                if(w==0) w = tex->width;
                if(h==0) h = tex->height;
                const bgfx::Memory* mem = bgfx::copy(data, pitch == UINT16_MAX ? w * h * tex->bpp : h * pitch);
                bgfx::updateTexture2D(tex->handle, layer, mip, x, y, w, h, mem, pitch);
            }
    
        void TextureLibrary::Shutdown(){
            for (auto& [_, tex] : m_Textures) {
                if (tex && tex->isValid()) {
                    bgfx::destroy(tex->handle);
                }
            }
            m_Textures.clear();
        }    
} // namespace MANIC
