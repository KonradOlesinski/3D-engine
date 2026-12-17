#include "PrimitiveRenderer.hpp"

#include <algorithm>
#include <GL/gl.h>
#include <cmath>

#include <glm/geometric.hpp>
#include <glm/glm.hpp>

namespace
{
void drawCubeFaces(float halfSize)
{
    glBegin(GL_QUADS);

    glColor3f(0.82f, 0.25f, 0.22f);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, halfSize);

    glColor3f(0.17f, 0.58f, 0.78f);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(-halfSize, -halfSize, -halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);

    glColor3f(0.96f, 0.76f, 0.18f);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-halfSize, -halfSize, -halfSize);
    glVertex3f(-halfSize, -halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);

    glColor3f(0.21f, 0.73f, 0.36f);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, halfSize);

    glColor3f(0.69f, 0.41f, 0.91f);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-halfSize, halfSize, halfSize);
    glVertex3f(halfSize, halfSize, halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);

    glColor3f(0.91f, 0.50f, 0.19f);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(-halfSize, -halfSize, halfSize);

    glEnd();
}

void drawTexturedFace(
    const glm::vec3& normal,
    const glm::vec3& v0,
    const glm::vec3& v1,
    const glm::vec3& v2,
    const glm::vec3& v3,
    float textureScale
)
{
    glNormal3f(normal.x, normal.y, normal.z);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(v0.x, v0.y, v0.z);
    glTexCoord2f(textureScale, 0.0f);
    glVertex3f(v1.x, v1.y, v1.z);
    glTexCoord2f(textureScale, textureScale);
    glVertex3f(v2.x, v2.y, v2.z);
    glTexCoord2f(0.0f, textureScale);
    glVertex3f(v3.x, v3.y, v3.z);
}

void drawTexturedTriangleFace(
    const glm::vec3& normal,
    const glm::vec3& v0,
    const glm::vec3& v1,
    const glm::vec3& v2,
    float textureScale
)
{
    const float scaled = std::max(textureScale, 0.05f);
    glNormal3f(normal.x, normal.y, normal.z);
    glTexCoord2f(0.5f * scaled, scaled);
    glVertex3f(v0.x, v0.y, v0.z);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(v1.x, v1.y, v1.z);
    glTexCoord2f(scaled, 0.0f);
    glVertex3f(v2.x, v2.y, v2.z);
}

void drawTriangleWithNormal(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 normal = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(normal.x, normal.y, normal.z);
    glVertex3f(a.x, a.y, a.z);
    glVertex3f(b.x, b.y, b.z);
    glVertex3f(c.x, c.y, c.z);
}
}

void PrimitiveRenderer::drawAxes(float axisLength)
{
    glLineWidth(2.0f);
    glBegin(GL_LINES);

    glColor3f(1.0f, 0.2f, 0.2f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(axisLength, 0.0f, 0.0f);

    glColor3f(0.2f, 1.0f, 0.2f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, axisLength, 0.0f);

    glColor3f(0.2f, 0.5f, 1.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, axisLength);

    glEnd();
}

void PrimitiveRenderer::drawGrid(int halfExtent, float spacing)
{
    glColor3f(0.35f, 0.38f, 0.45f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);

    const float maxCoord = static_cast<float>(halfExtent) * spacing;
    for (int i = -halfExtent; i <= halfExtent; ++i) {
        const float position = static_cast<float>(i) * spacing;

        glVertex3f(position, 0.0f, -maxCoord);
        glVertex3f(position, 0.0f, maxCoord);

        glVertex3f(-maxCoord, 0.0f, position);
        glVertex3f(maxCoord, 0.0f, position);
    }

    glEnd();
}

void PrimitiveRenderer::drawWireCube(float size)
{
    const float halfSize = size * 0.5f;

    glColor3f(0.95f, 0.95f, 0.98f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);

    glVertex3f(-halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);
    glVertex3f(-halfSize, -halfSize, -halfSize);

    glVertex3f(-halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, halfSize, halfSize);
    glVertex3f(halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, -halfSize, halfSize);

    glVertex3f(-halfSize, -halfSize, -halfSize);
    glVertex3f(-halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, -halfSize, -halfSize);
    glVertex3f(halfSize, -halfSize, halfSize);
    glVertex3f(halfSize, halfSize, -halfSize);
    glVertex3f(halfSize, halfSize, halfSize);
    glVertex3f(-halfSize, halfSize, -halfSize);
    glVertex3f(-halfSize, halfSize, halfSize);

    glEnd();
}

void PrimitiveRenderer::drawSolidCube(float size)
{
    drawCubeFaces(size * 0.5f);
}

void PrimitiveRenderer::drawTexturedCube(float size, float textureScale)
{
    const float halfSize = size * 0.5f;
    textureScale = std::max(textureScale, 0.05f);

    glBegin(GL_QUADS);

    drawTexturedFace(
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(-halfSize, -halfSize, halfSize),
        glm::vec3(halfSize, -halfSize, halfSize),
        glm::vec3(halfSize, halfSize, halfSize),
        glm::vec3(-halfSize, halfSize, halfSize),
        textureScale
    );

    drawTexturedFace(
        glm::vec3(0.0f, 0.0f, -1.0f),
        glm::vec3(halfSize, -halfSize, -halfSize),
        glm::vec3(-halfSize, -halfSize, -halfSize),
        glm::vec3(-halfSize, halfSize, -halfSize),
        glm::vec3(halfSize, halfSize, -halfSize),
        textureScale
    );

    drawTexturedFace(
        glm::vec3(-1.0f, 0.0f, 0.0f),
        glm::vec3(-halfSize, -halfSize, -halfSize),
        glm::vec3(-halfSize, -halfSize, halfSize),
        glm::vec3(-halfSize, halfSize, halfSize),
        glm::vec3(-halfSize, halfSize, -halfSize),
        textureScale
    );

    drawTexturedFace(
        glm::vec3(1.0f, 0.0f, 0.0f),
        glm::vec3(halfSize, -halfSize, halfSize),
        glm::vec3(halfSize, -halfSize, -halfSize),
        glm::vec3(halfSize, halfSize, -halfSize),
        glm::vec3(halfSize, halfSize, halfSize),
        textureScale
    );

    drawTexturedFace(
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(-halfSize, halfSize, halfSize),
        glm::vec3(halfSize, halfSize, halfSize),
        glm::vec3(halfSize, halfSize, -halfSize),
        glm::vec3(-halfSize, halfSize, -halfSize),
        textureScale
    );

    drawTexturedFace(
        glm::vec3(0.0f, -1.0f, 0.0f),
        glm::vec3(-halfSize, -halfSize, -halfSize),
        glm::vec3(halfSize, -halfSize, -halfSize),
        glm::vec3(halfSize, -halfSize, halfSize),
        glm::vec3(-halfSize, -halfSize, halfSize),
        textureScale
    );

    glEnd();
}

void PrimitiveRenderer::drawPyramid(float baseSize, float height)
{
    const float halfBase = baseSize * 0.5f;
    const glm::vec3 apex(0.0f, height, 0.0f);
    const glm::vec3 frontLeft(-halfBase, 0.0f, halfBase);
    const glm::vec3 frontRight(halfBase, 0.0f, halfBase);
    const glm::vec3 backRight(halfBase, 0.0f, -halfBase);
    const glm::vec3 backLeft(-halfBase, 0.0f, -halfBase);

    glBegin(GL_TRIANGLES);

    glColor3f(0.92f, 0.31f, 0.28f);
    drawTriangleWithNormal(apex, frontLeft, frontRight);

    glColor3f(0.23f, 0.78f, 0.48f);
    drawTriangleWithNormal(apex, frontRight, backRight);

    glColor3f(0.22f, 0.49f, 0.94f);
    drawTriangleWithNormal(apex, backRight, backLeft);

    glColor3f(0.98f, 0.74f, 0.24f);
    drawTriangleWithNormal(apex, backLeft, frontLeft);

    glEnd();

    glColor3f(0.76f, 0.76f, 0.82f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(frontLeft.x, frontLeft.y, frontLeft.z);
    glVertex3f(backLeft.x, backLeft.y, backLeft.z);
    glVertex3f(backRight.x, backRight.y, backRight.z);
    glVertex3f(frontRight.x, frontRight.y, frontRight.z);
    glEnd();
}

void PrimitiveRenderer::drawTexturedPyramid(float baseSize, float height, float textureScale)
{
    const float halfBase = baseSize * 0.5f;
    const glm::vec3 apex(0.0f, height, 0.0f);
    const glm::vec3 frontLeft(-halfBase, 0.0f, halfBase);
    const glm::vec3 frontRight(halfBase, 0.0f, halfBase);
    const glm::vec3 backRight(halfBase, 0.0f, -halfBase);
    const glm::vec3 backLeft(-halfBase, 0.0f, -halfBase);

    glBegin(GL_TRIANGLES);
    drawTexturedTriangleFace(
        glm::normalize(glm::cross(frontLeft - apex, frontRight - apex)),
        apex,
        frontLeft,
        frontRight,
        textureScale
    );
    drawTexturedTriangleFace(
        glm::normalize(glm::cross(frontRight - apex, backRight - apex)),
        apex,
        frontRight,
        backRight,
        textureScale
    );
    drawTexturedTriangleFace(
        glm::normalize(glm::cross(backRight - apex, backLeft - apex)),
        apex,
        backRight,
        backLeft,
        textureScale
    );
    drawTexturedTriangleFace(
        glm::normalize(glm::cross(backLeft - apex, frontLeft - apex)),
        apex,
        backLeft,
        frontLeft,
        textureScale
    );
    glEnd();

    glBegin(GL_QUADS);
    drawTexturedFace(
        glm::vec3(0.0f, -1.0f, 0.0f),
        frontLeft,
        backLeft,
        backRight,
        frontRight,
        textureScale
    );
    glEnd();
}

void PrimitiveRenderer::drawSphere(float radius, int sectors, int stacks)
{
    sectors = std::max(sectors, 3);
    stacks = std::max(stacks, 2);

    const float kPi = 3.14159265359f;
    const float sectorStep = 2.0f * kPi / sectors;
    const float stackStep = kPi / stacks;

    glBegin(GL_QUADS);
    for (int i = 0; i < stacks; ++i) {
        float stackAngle1 = kPi / 2.0f - i * stackStep;
        float stackAngle2 = kPi / 2.0f - (i + 1) * stackStep;
        
        float xy1 = radius * std::cos(stackAngle1);
        float y1 = radius * std::sin(stackAngle1);
        float xy2 = radius * std::cos(stackAngle2);
        float y2 = radius * std::sin(stackAngle2);

        for (int j = 0; j < sectors; ++j) {
            float sectorAngle1 = j * sectorStep;
            float sectorAngle2 = (j + 1) * sectorStep;

            float x1_1 = xy1 * std::cos(sectorAngle1);
            float z1_1 = xy1 * std::sin(sectorAngle1);
            float x2_1 = xy1 * std::cos(sectorAngle2);
            float z2_1 = xy1 * std::sin(sectorAngle2);
            
            float x1_2 = xy2 * std::cos(sectorAngle1);
            float z1_2 = xy2 * std::sin(sectorAngle1);
            float x2_2 = xy2 * std::cos(sectorAngle2);
            float z2_2 = xy2 * std::sin(sectorAngle2);

            if ((i + j) % 2 == 0) {
                glColor3f(0.85f, 0.35f, 0.35f);
            } else {
                glColor3f(0.95f, 0.85f, 0.25f);
            }

            glNormal3f(x1_1 / radius, y1 / radius, z1_1 / radius);
            glVertex3f(x1_1, y1, z1_1);
            
            glNormal3f(x1_2 / radius, y2 / radius, z1_2 / radius);
            glVertex3f(x1_2, y2, z1_2);

            glNormal3f(x2_2 / radius, y2 / radius, z2_2 / radius);
            glVertex3f(x2_2, y2, z2_2);
            
            glNormal3f(x2_1 / radius, y1 / radius, z2_1 / radius);
            glVertex3f(x2_1, y1, z2_1);
        }
    }
    glEnd();
}

void PrimitiveRenderer::drawTexturedSphere(float radius, int sectors, int stacks, float textureScale)
{
    sectors = std::max(sectors, 3);
    stacks = std::max(stacks, 2);
    textureScale = std::max(textureScale, 0.05f);

    const float kPi = 3.14159265359f;
    const float sectorStep = 2.0f * kPi / sectors;
    const float stackStep = kPi / stacks;

    glBegin(GL_QUADS);
    for (int i = 0; i < stacks; ++i) {
        const float stackAngle1 = kPi / 2.0f - i * stackStep;
        const float stackAngle2 = kPi / 2.0f - (i + 1) * stackStep;

        const float xy1 = radius * std::cos(stackAngle1);
        const float y1 = radius * std::sin(stackAngle1);
        const float xy2 = radius * std::cos(stackAngle2);
        const float y2 = radius * std::sin(stackAngle2);

        const float v1 = (static_cast<float>(i) / static_cast<float>(stacks)) * textureScale;
        const float v2 = (static_cast<float>(i + 1) / static_cast<float>(stacks)) * textureScale;

        for (int j = 0; j < sectors; ++j) {
            const float sectorAngle1 = j * sectorStep;
            const float sectorAngle2 = (j + 1) * sectorStep;

            const float x1_1 = xy1 * std::cos(sectorAngle1);
            const float z1_1 = xy1 * std::sin(sectorAngle1);
            const float x2_1 = xy1 * std::cos(sectorAngle2);
            const float z2_1 = xy1 * std::sin(sectorAngle2);

            const float x1_2 = xy2 * std::cos(sectorAngle1);
            const float z1_2 = xy2 * std::sin(sectorAngle1);
            const float x2_2 = xy2 * std::cos(sectorAngle2);
            const float z2_2 = xy2 * std::sin(sectorAngle2);

            const float u1 = (static_cast<float>(j) / static_cast<float>(sectors)) * textureScale;
            const float u2 = (static_cast<float>(j + 1) / static_cast<float>(sectors)) * textureScale;

            glNormal3f(x1_1 / radius, y1 / radius, z1_1 / radius);
            glTexCoord2f(u1, v1);
            glVertex3f(x1_1, y1, z1_1);

            glNormal3f(x1_2 / radius, y2 / radius, z1_2 / radius);
            glTexCoord2f(u1, v2);
            glVertex3f(x1_2, y2, z1_2);

            glNormal3f(x2_2 / radius, y2 / radius, z2_2 / radius);
            glTexCoord2f(u2, v2);
            glVertex3f(x2_2, y2, z2_2);

            glNormal3f(x2_1 / radius, y1 / radius, z2_1 / radius);
            glTexCoord2f(u2, v1);
            glVertex3f(x2_1, y1, z2_1);
        }
    }
    glEnd();
}

void PrimitiveRenderer::drawTexturedPlane(float width, float depth, float textureScale)
{
    const float halfWidth = width * 0.5f;
    const float halfDepth = depth * 0.5f;
    textureScale = std::max(textureScale, 0.05f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-halfWidth, 0.0f, -halfDepth);
    glTexCoord2f(0.0f, textureScale);
    glVertex3f(-halfWidth, 0.0f, halfDepth);
    glTexCoord2f(textureScale, textureScale);
    glVertex3f(halfWidth, 0.0f, halfDepth);
    glTexCoord2f(textureScale, 0.0f);
    glVertex3f(halfWidth, 0.0f, -halfDepth);
    glEnd();
}
