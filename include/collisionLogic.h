#pragma once

#include <vector>

#include "transform.h"
#include "gameObject.h"

// Forward declaration.
class CollisionProperties;

// Purely a virtual class,
//interface for the CollisionCore to interact with GameObjects through.
class ICollideableLogic
{
public:
    // Set default destructor.
    virtual ~ICollideableLogic() = default;

    // Purely virtual function for GameObjects to inherit.
    virtual CollisionProperties& getCollisionProperties() = 0;
};

class CollisionProperties // Properties component of GameObjects, used in collision logic.
{
private:
    // Bool to store the object's current collision status.
    bool isColliding;
    // Also array of eventual objects this one is in collision with.
    std::vector<const GameObject*> collidesWith;
    // Private constructor.
    CollisionProperties()
        : isColliding(false)
    {}

public:
    // Public factories.
    static CollisionProperties makeCollisionProperties();

    // Simple Getters and Setters.
    bool getIsColliding() const { return isColliding; }
    std::vector<const GameObject*> getCollidesWith() const { return collidesWith; }

    void addCollider(const GameObject& object);

    // Clear function to clear out collision queue each frame.
    void clear();
};

// Namespace used for all Request packet data.
namespace myQueries 
{

    // CollisionPacket is a query sent from any MovementCore asking
    // the CollisionCore for possible collisions occcuring,
    // upon attempted movement.
    struct CollisionPacket 
    {
        // Intent to move this frame.
        bool intent = false;
        // Target position, rotation, possibly scale.
        ObjectTransform targetTransform = ObjectTransform({0.0f,0.0f},0.0f,1.0f);
        // Constant reference back to the object.
        // Used by CollisionCore to avoid checking the object's
        // target position against it's old position.
        const ICollideableLogic* object = nullptr;
    };
};