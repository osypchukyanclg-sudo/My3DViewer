#include "GeometryPrimitives.h"

namespace GeometryPrimitives
{
    std::vector<Vertex> createCubeVertices()
    {
        std::vector<Vertex> out;
        out.reserve(36);

        const glm::vec3 p[8] = {
            {-0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f,  0.5f},
            { 0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f},
            {-0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f, -0.5f},
            { 0.5f,  0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f}
        };

        const glm::vec3 normals[6] = {
            { 0.0f,  0.0f,  1.0f}, { 0.0f,  0.0f, -1.0f},
            {-1.0f,  0.0f,  0.0f}, { 1.0f,  0.0f,  0.0f},
            { 0.0f,  1.0f,  0.0f}, { 0.0f, -1.0f,  0.0f}
        };

        const glm::vec3 colors[6] = {
            {1.0f, 0.2f, 0.2f}, {0.2f, 1.0f, 0.2f},
            {0.2f, 0.4f, 1.0f}, {1.0f, 1.0f, 0.2f},
            {1.0f, 0.2f, 1.0f}, {0.2f, 1.0f, 1.0f}
        };

        const int faces[6][6] = {
            {0, 1, 2, 0, 2, 3}, {5, 4, 7, 5, 7, 6},
            {4, 0, 3, 4, 3, 7}, {1, 5, 6, 1, 6, 2},
            {3, 2, 6, 3, 6, 7}, {4, 5, 1, 4, 1, 0}
        };

        for (int f = 0; f < 6; ++f)
            for (int i = 0; i < 6; ++i)
                out.push_back({p[faces[f][i]], normals[f], colors[f]});

        return out;
    }

    std::vector<Vertex> createPyramidVertices()
    {
        std::vector<Vertex> out;
        out.reserve(18);

        glm::vec3 p0{-0.5f, 0.0f, -0.5f};
        glm::vec3 p1{+0.5f, 0.0f, -0.5f};
        glm::vec3 p2{+0.5f, 0.0f, +0.5f};
        glm::vec3 p3{-0.5f, 0.0f, +0.5f};
        glm::vec3 top{0.0f, 0.8f, 0.0f};

        glm::vec3 cBase{0.7f, 0.7f, 0.7f};
        glm::vec3 c1{1.0f, 0.2f, 0.2f};
        glm::vec3 c2{0.2f, 1.0f, 0.2f};
        glm::vec3 c3{0.2f, 0.4f, 1.0f};
        glm::vec3 c4{1.0f, 1.0f, 0.2f};

        auto pushTri = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 col)
        {
            glm::vec3 n = glm::normalize(glm::cross(b - a, c - a));
            out.push_back({a, n, col});
            out.push_back({b, n, col});
            out.push_back({c, n, col});
        };

        pushTri(p0, p1, p2, cBase);
        pushTri(p2, p3, p0, cBase);
        pushTri(p1, p0, top, c1);
        pushTri(p2, p1, top, c2);
        pushTri(p3, p2, top, c3);
        pushTri(p0, p3, top, c4);

        return out;
    }
}
