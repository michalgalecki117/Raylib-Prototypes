#pragma once
#include "raylib.h"
#include "rendering.h"
#include "shapes.h"
#include "transform.h"

#include <memory>

class GameObject // GameObject class to hold and manage world obstacles.
{
protected:
    // Stores renderer for drawing itself.
    std::unique_ptr<Drawable> renderer;
    // Stores texture if it has one.
    Texture2D texture;
    // Stores its shape, for collisions and drawing.
    std::unique_ptr<Shape> collisionShape;
    // Stores its position, rotation and scale.
    ObjectTransform transform;
    // Logic flag for collision checks.
    bool collider;
    // Logic flag for world edges creation.
    bool overrideTerrain;

    // Constructor with variables kept private for safe obstacle building.
    GameObject(std::unique_ptr<Drawable> renderer, std::unique_ptr<Shape> collisionShape, ObjectTransform transform, bool collider = true, bool overrideTerrain = false);

public:
    // Public GameObject factories for safe building.
    static GameObject makeGameObject(std::unique_ptr<Shape> collisionShape, ObjectTransform transform, Color color = BLACK);
    static GameObject makeGameObject(const Texture2D& texture, std::unique_ptr<Shape> collisionShape, ObjectTransform transform);
    static GameObject makeGameObject(std::unique_ptr<Shape> collisionShape, ObjectTransform transform, bool collider, Color color = BLACK);
    static GameObject makeGameObject(const Texture2D& texture, std::unique_ptr<Shape> collisionShape, ObjectTransform transform,  bool collider);
    static GameObject makeGameObject(std::unique_ptr<Shape> collisionShape, ObjectTransform transform, bool collider, bool overrideTerrain, Color color = BLACK);
    static GameObject makeGameObject(const Texture2D& texture, std::unique_ptr<Shape> collisionShape, ObjectTransform transform,  bool collider, bool overrideTerrain);

    // Simple Getters and Setters.
    ObjectTransform getTransform() const { return transform; }
    Shape& getShape() const { return *collisionShape; }

    // Refresh renderer.
    virtual void refreshRenderer(const Texture2D& texture);

    // Simple drawing.
    virtual void draw();
};