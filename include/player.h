#pragma once

#include <memory>
#include <cmath>

#include "rendering.h"
#include "shapes.h"
#include "transform.h"
#include "gameObject.h"
#include "collisionLogic.h"

class MovementCore // Movement engine of simple moving objects. 
{
private:
    // Reference to parent object's transform.
    ObjectTransform& transform;
    // Object's speed and direction.
    float speed;
    float direction;
    float targetDirection;
    float targetRotation;

    // Private constructor.
    // Transform not constant as the movement engine should modify it.    
    MovementCore(ObjectTransform& transform);

public:
    // Public factories.
    static MovementCore makeMovementCore(ObjectTransform& transform);

    // Simple Getters and Setters.
    float getSpeed() const { return speed; }
    void setSpeed(float speed);

    float getDirection() const { return direction; }
    void setTargetDirection(float direction) { this->targetDirection = direction; }
    void setTargetDirectionDegrees(float direction);

    float getRotation() const { return transform.getRotation(); }
    void setTargetRotation(float rotation) { this->targetRotation = rotation; }
    void setTargetRotationDegrees(float rotation);

    // Attempt movement, send query to CollisionCore to check collisions first.
    myQueries::CollisionPacket attempt(const ICollideableLogic& object);
    // Update movement.
    void update();
    void update(const CollisionProperties& CollisionProperties);
};

// Main Player class is also a GameObject and collision logic.
class Player : public GameObject, public ICollideableLogic 
{
private:
    // Stores a logic component, MovementCore responsible for moving the object.
    MovementCore movement;
    // Stores a logic component, CollisionProperties responsible for collision resolution.
    CollisionProperties collisionProperties;

    // Class variable to check if player object already exists.
    static inline bool exists = false;

    // Private constructor.
    Player(std::unique_ptr<Drawable> renderer, std::unique_ptr<Shape> collisionShape, ObjectTransform transform);

public:
    // Public factories.
    static std::unique_ptr<Player> makePlayer(std::unique_ptr<Shape> collisionShape, ObjectTransform transform, Color color = BLACK);
    static std::unique_ptr<Player> makePlayer(Texture2D texture, std::unique_ptr<Shape> collisionShape, ObjectTransform transform);

    // Public destructor redifined.
    ~Player() { exists = false; }

    // Delegation to movement component.
    float getSpeed() const { return movement.getSpeed(); }
    void setSpeed(float speed) { movement.setSpeed(speed); }
    float getDirection() const { return movement.getDirection(); }
    void setTargetDirection(float direction) { movement.setTargetDirection(direction); }
    void setTargetDirectionDegrees(float direction) {movement.setTargetDirectionDegrees(direction); }
    float getRotation() const { return transform.getRotation(); }
    void setTargetRotation(float rotation) { movement.setTargetRotation(rotation); }
    void setTargetRotationDegrees(float rotation) { movement.setTargetRotationDegrees(rotation); }

    // Implementation of ICollideableLogic.
    CollisionProperties& getCollisionProperties() override { return collisionProperties; }
    const GameObject& getGameObject() const override { return *this; }

    const ObjectTransform& getTransform() const { return transform; }

    myQueries::CollisionPacket attempt();
    void update() { movement.update(collisionProperties); }

    void draw() override;
};