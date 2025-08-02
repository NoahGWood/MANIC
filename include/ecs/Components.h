#pragma once
#include <common/Base.h>
#include <imgui.h>

namespace MANIC
{
    enum class FillPattern { Solid, Diagonal45, Diagonal135, CrossHatch, Dots };
    enum class ShapeType { Polygon, Rectangle, Line, Circle, Ellipse };

    struct TagComponent{
        std::string name;

        TagComponent() = default;
        TagComponent(const std::string& n) : name(n) {}
    };

    struct TransformComponent{
        glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::quat rotation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f); // Identity
        glm::vec3 scale = glm::vec3(1.0f);

        glm::mat4 GetMatrix() const {
            glm::mat4 t = glm::translate(glm::mat4(1.0f), position);
            glm::mat4 r = glm::toMat4(rotation);
            glm::mat4 s = glm::scale(glm::mat4(1.0f), scale);
            return t * r * s;
        }

        glm::vec3 GetEulerDegrees() const {
            return glm::degrees(glm::eulerAngles(rotation));
        }

        void SetEulerDegrees(const glm::vec3& eulerDeg){
            glm::vec3 radians = glm::radians(eulerDeg);
            rotation = glm::quat(radians);
        }

        glm::vec3 Forward() const {
            glm::quat q = rotation;
            return glm::normalize(q * glm::vec3(0,0,1));
        }

        glm::vec3 Up() const {
            glm::quat q = rotation;
            return glm::normalize(q * glm::vec3(0,1,0));
        }


        glm::vec3 Right() const {
            glm::quat q = rotation;
            return glm::normalize(q * glm::vec3(1,0,0));
        }

        void SetFromMatrix(const glm::mat4& matrix)
        {
            // Extract translation
            position = glm::vec3(matrix[3]);

            // Extract scale (length of each axis)
            scale.x = glm::length(glm::vec3(matrix[0]));
            scale.y = glm::length(glm::vec3(matrix[1]));
            scale.z = glm::length(glm::vec3(matrix[2]));

            // Remove scale from matrix to get pure rotation
            glm::mat3 rotMat = glm::mat3(
                glm::vec3(matrix[0]) / scale.x,
                glm::vec3(matrix[1]) / scale.y,
                glm::vec3(matrix[2]) / scale.z
            );

            rotation = glm::quat_cast(rotMat);
        }


        TransformComponent() = default;
    };
    
    struct MeshComponent{
        std::string name;
        MeshComponent() = default;
        MeshComponent(const std::string& n) : name(){}
    };

    struct MaterialComponent{
        std::string texture;
        std::string shader;
        MaterialComponent() = default;
        MaterialComponent(const std::string& tex,const std::string& shade) : texture(texture), shader(shader) {}
    };

    struct ShapeComponent {
        ShapeType type;
        std::vector<ImVec2> vertices;
        std::string layer;
        // bool selected = false;
        // bool hovered = false;
        // int hoveredVertex = -1;
    };

    struct NetComponent{

    };

    struct LayerComponent{
        std::string name;
        ImVec4 color;
        bool visible = true;
        // FillPattern pattern = FillPattern::Solid;
        // int thickness = 1.0f;
    };

    struct UIPanelComponent{
        std::string title;
        bool isOpen = true;
        std::function<void()> drawCallback;
    };

    struct LineComponent{
        glm::vec3 start = {0.0f,0.0f,0.0f};
        glm::vec3 end = {1.0f,1.0f,1.0f};
        uint32_t color = 0xffffffff; // RGBA

        LineComponent() = default;
        LineComponent(const glm::vec3 _start) : start(_start){}
        LineComponent(const glm::vec3 _start,const glm::vec3 _end) :
            start(_start), end(_end) {}
        LineComponent(const glm::vec3 _start,const glm::vec3 _end, uint32_t _color) :
            start(_start), end(_end), color(_color) {}
    };

    struct GridComponent{
        float spacing = 10;
        int range = 50;
        std::vector<LineComponent> lines;

        GridComponent() = default;
        void AddLine(const LineComponent& line) { lines.push_back(line); }
        void AddLine(const glm::vec3 start,const glm::vec3 end, uint32_t color) {
            lines.push_back(LineComponent(start, end, color));
        }
    };

    struct CameraComponent{
        bool primary = true;
        float fov = 60.0f;
        float nearClip = 0.1f;
        float farClip = 100.0f;
        bool orthographic = false;
        float orthoSize = 10.0f;

        // Runtime calculated matrices
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 proj = glm::mat4(1.0f);
    };
} // namespace MANIC
