#include "rendering.h"
#include <memory>
#include <vector>
#include <cmath>
#include "CDT/CDT.h"


//-------------------------------------------------------------------------------------------------------------------------------
// ShapeDrawer Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Factory function of Drawable interface. 
// It makes the ShapeDrawer when provided a color and shape.
std::unique_ptr<Drawable> Drawable::makeDrawer(const Color& color, const Shape& shape) 
{
    return std::unique_ptr<Drawable>(new ShapeDrawer(color, shape));
}

// draw function of the ShapeDrawer class.
// Draws its shape in its given color at the position, rotation and scale indicated by transform.
void ShapeDrawer::draw(const ObjectTransform& transform) const
{
    const Vector2 position = transform.getPosition();
    const float rotation = transform.getRotation();
    const float scale = transform.getScale();
    const Vector2 middle = shape.getMiddle();

    Vector2 trueMiddle;
    trueMiddle.x = position.x + middle.x;
    trueMiddle.y = position.y + middle.y;

    float radians = rotation * DEG2RAD;
    float cosA = cos(radians);
    float sinA = sin(radians);

    auto translateVertex = [&](Vector2 vertex) 
        {
            float relX = vertex.x - middle.x;
            float relY = vertex.y - middle.y;

            float scaledX = relX * scale;
            float scaledY = relY * scale;

            float rotX = (scaledX * cosA) - (scaledY * sinA);
            float rotY = (scaledX * sinA) + (scaledY * cosA);

            return (Vector2){rotX + position.x, rotY + position.y};
        };


    if (const auto* circle = dynamic_cast<const TCircle*>(&shape)) 
    {
        DrawCircleV(trueMiddle, circle->getRadius(), color);
    }

    if (const auto* rectangle = dynamic_cast<const TRectangle*>(&shape)) 
    {
        Vector2 size = rectangle->getSize();
        
        float width = size.x * scale;
        float height = size.y * scale;

        Rectangle rect = {
            trueMiddle.x - (width / 2.0f), 
            trueMiddle.y - (height / 2.0f), 
            width, 
            height
        };

        Vector2 tmpMiddle = {width / 2.0f, height / 2.0f};
        DrawRectanglePro(
            rect,
            tmpMiddle,
            rotation,
            color
        );
    }

    if (const auto* triangle = dynamic_cast<const TTriangle*>(&shape)) 
    {
        std::vector<Vector2> pos = triangle->getVertices();
        Vector2 pos1 = pos[0];
        Vector2 pos2 = pos[1];
        Vector2 pos3 = pos[2]; 

        Vector2 realPos1 = translateVertex(pos1);
        Vector2 realPos2 = translateVertex(pos2);
        Vector2 realPos3 = translateVertex(pos3);

        DrawTriangle(realPos1, realPos2, realPos3,color);

    }

    if (const auto* line = dynamic_cast<const TLine*>(&shape)) 
    {
        std::vector<Vector2> pos = line->getVertices();
        Vector2 pos1 = pos[0];
        Vector2 pos2 = pos[1]; 

        Vector2 realPos1 = translateVertex(pos1);
        Vector2 realPos2 = translateVertex(pos2);

        DrawLineV(realPos1, realPos2,color);
    }

    if (const auto* polygon = dynamic_cast<const TPolygon*>(&shape)) 
    {
        const std::vector<CDT::V2d<double>>& points = polygon->getPoints();
        const std::vector<CDT::Triangle>& triangles = polygon->getTriangles();

        if (points.empty() || triangles.empty()) 
        {
            return;
        }

        // 2. Fill CDT triangles, normalizing winding to match raylib's DrawTriangle.
        auto signedArea2 = [](Vector2 a, Vector2 b, Vector2 c) -> float {
            return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
        };

        for (const CDT::Triangle& t : triangles) 
        {
            size_t i0 = t.vertices[0];
            size_t i1 = t.vertices[1];
            size_t i2 = t.vertices[2];

            if (i0 >= points.size() || i1 >= points.size() || i2 >= points.size()) 
            {
                continue;
            }

            Vector2 v0 = translateVertex({ static_cast<float>(points[i0].x), static_cast<float>(points[i0].y) });
            Vector2 v1 = translateVertex({ static_cast<float>(points[i1].x), static_cast<float>(points[i1].y) });
            Vector2 v2 = translateVertex({ static_cast<float>(points[i2].x), static_cast<float>(points[i2].y) });

            // Skip degenerate slivers, otherwise draw with consistent winding.
            if (std::fabs(signedArea2(v0, v1, v2)) < 1e-4f) 
            {
                continue;
            }

            // If CDT/raylib disagrees on winding for your build, draw both orders
            // only if the first one still leaves gaps—start with v0, v2, v1.
            DrawTriangle(v0, v2, v1, color);
        }
    }
}


//-------------------------------------------------------------------------------------------------------------------------------
// TextureDrawer Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Factory function of Drawable interface. 
// It makes the TextureDrawer when provided a texture.
std::unique_ptr<Drawable> Drawable::makeDrawer(const Texture2D& texture)
{
    return std::unique_ptr<Drawable>(new TextureDrawer(texture));
}

// draw function of the TextureDrawer class.
// Draws its loaded texture at the position, rotation and scale indicated by transform.
void TextureDrawer::draw(const ObjectTransform& transform) const
{
    const Vector2& position = transform.getPosition();
    const float& rotation = transform.getRotation();
    const float& scale = transform.getScale();

    float width = static_cast<float>(texture.width) * scale;
    float height = static_cast<float>(texture.height) * scale;

    DrawTexturePro(
        texture,
        (Rectangle){ 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height)},          
        (Rectangle){ position.x, position.y, width, height },    
        (Vector2){ width * 0.5f, height * 0.5f },                                              
        rotation,                                                           
        WHITE                                                           
    );

}