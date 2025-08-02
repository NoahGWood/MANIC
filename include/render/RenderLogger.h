#pragma once
#include <common/Base.h>
#include <bgfx/bgfx.h>

namespace MANIC
{
    class RenderLogger : public bgfx::CallbackI {
        public:
            virtual void fatal(const char* filePath, uint16_t line, bgfx::Fatal::Enum code, const char* str) override {
                CORE_FATAL("[BGFX] FATAL: {} ({}:{})", str, filePath, line);
            }

            virtual void traceVargs(const char* filePath, uint16_t line, const char* format, va_list argList) override {
                char buffer[1024];
                vsnprintf(buffer, sizeof(buffer), format, argList);

                // Highlight shader/program issues
                if (strstr(buffer, "Program") || strstr(buffer, "Shader") || strstr(buffer, "Attrib") || strstr(buffer, "varying")) {
                    CORE_WARN("[BGFX] TRACE: {} ({}:{})", buffer, filePath, line);
                } else {
                    CORE_TRACE("[BGFX] {}", buffer);
                }
            }
            // Optional: Override cache hooks to confirm shader load/write (can log here too)
            uint32_t cacheReadSize(uint64_t id) override {
                CORE_TRACE("[BGFX] cacheReadSize: {}", id);
                return 0;
            }
            bool cacheRead(uint64_t id, void* data, uint32_t size) override {
                CORE_TRACE("[BGFX] cacheRead: {}", id);
                return false;
            }
            void cacheWrite(uint64_t id, const void* data, uint32_t size) override {
                CORE_TRACE("[BGFX] cacheWrite: {}", id);
            }

            // Stub rest
            void profilerBegin(const char*, uint32_t, const char*, uint16_t) override {}
            void profilerBeginLiteral(const char*, uint32_t, const char*, uint16_t) override {}
            void profilerEnd() override {}
            void screenShot(const char*, uint32_t, uint32_t, uint32_t, const void*, uint32_t, bool) override {}
            void captureBegin(uint32_t, uint32_t, uint32_t, bgfx::TextureFormat::Enum, bool) override {}
            void captureEnd() override {}
            void captureFrame(const void*, uint32_t) override {}
    };
} // namespace MANIC
