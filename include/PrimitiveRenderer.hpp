#pragma once

class PrimitiveRenderer
{
public:
    static void drawAxes(float axisLength = 2.5f);
    static void drawGrid(int halfExtent = 10, float spacing = 1.0f);
    static void drawWireCube(float size = 1.0f);
    static void drawSolidCube(float size = 1.0f);
    static void drawTexturedCube(float size = 1.0f, float textureScale = 1.0f);
    static void drawPyramid(float baseSize = 1.2f, float height = 1.4f);
    static void drawTexturedPyramid(float baseSize = 1.2f, float height = 1.4f, float textureScale = 1.0f);
    static void drawSphere(float radius = 1.0f, int sectors = 16, int stacks = 16);
    static void drawTexturedSphere(
        float radius = 1.0f,
        int sectors = 16,
        int stacks = 16,
        float textureScale = 1.0f
    );
    static void drawTexturedPlane(float width = 1.0f, float depth = 1.0f, float textureScale = 1.0f);
};
