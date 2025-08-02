#include <common/Base.h>
#include <render/DefaultShapes.h>
#include <render/MeshLibrary.h>
#include <bx/bx.h>
#include <bx/math.h>

namespace MANIC
{   
    std::shared_ptr<Mesh> CreateQuad(MeshLibrary*  ml){
        auto layout = CreateDefaultLayout();
        static Vertex s_QuadVerts[] = {
            { -0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f }, // Top-left
            {  0.5f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f }, // Top-right
            {  0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f }, // Bottom-right
            { -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f }  // Bottom-left
        };
        static uint16_t s_QuadIndices[] = { 0, 2, 1, 0, 3, 2 };

        auto m = ml->Create("unit_quad", s_QuadVerts, sizeof(s_QuadVerts), s_QuadIndices, sizeof(s_QuadIndices), layout);
        return m;
    }
    std::shared_ptr<Mesh> CreateCube(MeshLibrary*  ml){
        auto layout = CreateDefaultLayout();
        static Vertex s_CubeVerts[] = {
            // Front (+Z)
            { -0.5f,-0.5f, 0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f },
            { 0.5f,-0.5f, 0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f },
            { 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f },
            { -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f },
            // Back (-Z)
            {  0.5f,-0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f },
            { -0.5f,-0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f },
            { -0.5f, 0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f },
            {  0.5f, 0.5f,-0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f },
            // Left (-X)
            { -0.5f,-0.5f,-0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f },
            { -0.5f,-0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
            { -0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
            { -0.5f, 0.5f,-0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            // Right (+X)
            { 0.5f,-0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f },
            { 0.5f,-0.5f,-0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f },
            { 0.5f, 0.5f,-0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f },
            { 0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f },
            // Top (+Y)
            { -0.5f, 0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f },
            { 0.5f, 0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f },
            { 0.5f, 0.5f,-0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f },
            { -0.5f, 0.5f,-0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f },
            // Bottom (-Y)
            { -0.5f,-0.5f,-0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f },
            { 0.5f,-0.5f,-0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f },
            { 0.5f,-0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f },
            { -0.5f,-0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f },
        };

        uint16_t s_CubeIndices[] = {
            0,2,1, 2,0,3,      // Front
            4,6,5, 6,4,7,      // Back
            8,10,9, 10,8,11,   // Left
            12,14,13, 14,12,15,// Right
            16,18,17, 18,16,19,// Top
            20,22,21, 22,20,23 // Bottom
        };

        auto m = ml->Create("unit_cube", s_CubeVerts, sizeof(s_CubeVerts), s_CubeIndices, sizeof(s_CubeIndices), layout);
        return m;
    }
    std::shared_ptr<Mesh> CreateSphere(MeshLibrary* ml, int stacks, int slices, float radius){
        auto layout = CreateDefaultLayout();
        std::vector<Vertex> vertices;
        std::vector<uint16_t> indices;
        // Generate vertices
        for(int i=0; i<=stacks; ++i){
            float v = (float)i / stacks;
            float phi = v * bx::kPi; 

            for(int j=0; j<=slices; ++j){
                float u = (float)j/slices;
                float theta = u * bx::kPi2;
                float x = radius * sinf(phi) * cosf(theta);
                float y = radius * cosf(phi);
                float z = radius * sinf(phi) * sinf(theta);
                // Normal is just normalized positiion
                glm::vec3 normal = glm::normalize(glm::vec3(x,y,z));
                vertices.push_back({ x, y, z, normal.x, normal.y, normal.z, u, v });
            }
        }
        // Generate indices
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < slices; ++j) {
                int first = i * (slices + 1) + j;
                int second = first + slices + 1;

                indices.push_back(first);
                indices.push_back(first + 1);
                indices.push_back(second);

                indices.push_back(second);
                indices.push_back(first + 1);
                indices.push_back(second + 1);
            }
        }
        std::string name = "unit_sphere_" + std::to_string(stacks) + "x" + std::to_string(slices);
        auto m = ml->Create(name, vertices.data(),
            vertices.size() * sizeof(Vertex), indices.data(),
            indices.size() * sizeof(uint16_t),
            layout);
        return m;
    }
} // namespace MANIC
