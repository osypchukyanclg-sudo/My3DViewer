#include "OpenglRenderSystem.h"
#include <glm/gtc/type_ptr.hpp>

void OpenglRenderSystem::init()
{
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void OpenglRenderSystem::clearDisplay(float r, float g, float b)
{
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void OpenglRenderSystem::setViewport(double x, double y, double width, double height)
{
    glViewport(static_cast<GLint>(x), static_cast<GLint>(y), static_cast<GLsizei>(width), static_cast<GLsizei>(height));
}

void OpenglRenderSystem::renderTriangleSoup(const std::vector<Vertex>& vertices)
{
    renderData(GL_TRIANGLES, vertices);
}

void OpenglRenderSystem::renderLines(const std::vector<Vertex>& vertices)
{
    renderData(GL_LINES, vertices);
}

void OpenglRenderSystem::setupLight(uint32_t index, glm::vec3 position, glm::vec3 Ia, glm::vec3 Id, glm::vec3 Is)
{
    if (index >= 8) return;

    GLenum lightId = GL_LIGHT0 + index;
    GLfloat pos[] = {position.x, position.y, position.z, 1.0f};
    GLfloat ambient[] = {Ia.r, Ia.g, Ia.b, 1.0f};
    GLfloat diffuse[] = {Id.r, Id.g, Id.b, 1.0f};
    GLfloat specular[] = {Is.r, Is.g, Is.b, 1.0f};

    glEnable(GL_LIGHTING);
    glLightfv(lightId, GL_POSITION, pos);
    glLightfv(lightId, GL_AMBIENT, ambient);
    glLightfv(lightId, GL_DIFFUSE, diffuse);
    glLightfv(lightId, GL_SPECULAR, specular);
}

void OpenglRenderSystem::turnLight(uint32_t index, bool enable)
{
    if (index >= 8) return;

    GLenum lightId = GL_LIGHT0 + index;
    if (enable) glEnable(lightId);
    else glDisable(lightId);
}

void OpenglRenderSystem::setWorldMatrix(const glm::mat4& matrix) { m_worldMatrix = matrix; }
const glm::mat4& OpenglRenderSystem::getWorldMatrix() const { return m_worldMatrix; }

void OpenglRenderSystem::setViewMatrix(const glm::mat4& matrix) { m_viewMatrix = matrix; }
const glm::mat4& OpenglRenderSystem::getViewMatrix() const { return m_viewMatrix; }

void OpenglRenderSystem::setProjectionMatrix(const glm::mat4& matrix) { m_projectionMatrix = matrix; }
const glm::mat4& OpenglRenderSystem::getProjectionMatrix() const { return m_projectionMatrix; }

void OpenglRenderSystem::renderData(GLenum mode, const std::vector<Vertex>& vertices)
{
    glMatrixMode(GL_PROJECTION);
    glLoadMatrixf(glm::value_ptr(m_projectionMatrix));

    glMatrixMode(GL_MODELVIEW);
    glm::mat4 modelView = m_viewMatrix * m_worldMatrix;
    glLoadMatrixf(glm::value_ptr(modelView));

    glBegin(mode);
    for (const auto& v : vertices)
    {
        glNormal3f(v.normal.x, v.normal.y, v.normal.z);
        glColor3f(v.color.x, v.color.y, v.color.z);
        glVertex3f(v.position.x, v.position.y, v.position.z);
    }
    glEnd();
}
