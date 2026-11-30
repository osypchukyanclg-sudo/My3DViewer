#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <cstdint>
#include <vector>
#include "Vertex.h"

class OpenglRenderSystem
{
public:
    void init();
    void clearDisplay(float r, float g, float b);
    void setViewport(double x, double y, double width, double height);

    void renderTriangleSoup(const std::vector<Vertex>& vertices);
    void renderLines(const std::vector<Vertex>& vertices);

    void setupLight(uint32_t index, glm::vec3 position, glm::vec3 Ia, glm::vec3 Id, glm::vec3 Is);
    void turnLight(uint32_t index, bool enable);

    void setWorldMatrix(const glm::mat4& matrix);
    const glm::mat4& getWorldMatrix() const;

    void setViewMatrix(const glm::mat4& matrix);
    const glm::mat4& getViewMatrix() const;

    void setProjectionMatrix(const glm::mat4& matrix);
    const glm::mat4& getProjectionMatrix() const;

private:
    void renderData(GLenum mode, const std::vector<Vertex>& vertices);

    glm::mat4 m_worldMatrix{1.0f};
    glm::mat4 m_viewMatrix{1.0f};
    glm::mat4 m_projectionMatrix{1.0f};
};
