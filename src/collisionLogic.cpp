#include "collisionLogic.h"

//-------------------------------------------------------------------------------------------------------------------------------
// CollisionProperties Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Public factories.
CollisionProperties CollisionProperties::makeCollisionProperties() 
{
    return CollisionProperties();
}


// Simple Getters and Setters.
void CollisionProperties::addCollider(const GameObject& object) 
{
    collidesWith.push_back(&object);
}

// Clear function to clear out collision queue each frame.
void CollisionProperties::clear() 
{
    isColliding = false;
    collidesWith.clear();
}

