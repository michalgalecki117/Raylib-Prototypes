#pragma once

#include <vector>
#include <map>
#include <numeric>

#include "transform.h"
#include "gameObject.h"
#include "worldgen.h"
#include "shapes.h"

// Forward declaration.
class CollisionProperties;

// Purely a virtual class,
//interface for the CollisionCore to interact with GameObjects through.
class ICollideableLogic
{
public:
    // Set default destructor.
    virtual ~ICollideableLogic() = default;

    // Purely virtual functions for GameObject and its descendents to inherit.
    virtual CollisionProperties& getCollisionProperties() = 0;
    virtual const GameObject& getGameObject() const = 0;
};

class CollisionProperties // Properties component of GameObjects, used in collision logic.
{
private:
    // Bool to store the object's current collision status.
    bool isColliding;
    // Also array of eventual objects this one is in collision with.
    std::vector<const GameObject*> collidesWith;
    // Aswell as one for pure edges of the world border.
    std::vector<std::pair<Vector2, Vector2>> collidesWithEdges;
    // Private constructor.
    CollisionProperties()
        : isColliding(false)
    {}

public:
    // Public factories.
    static CollisionProperties makeCollisionProperties();

    // Simple Getters and Setters.
    bool getIsColliding() const { return isColliding; }
    const std::vector<const GameObject*> getCollidesWith() const { return collidesWith; }
    const std::vector<std::pair<Vector2, Vector2>> getCollidesWithEdges() const { return collidesWithEdges; }

    void addCollider(const GameObject& object);
    void addCollider(const std::pair<Vector2, Vector2>& edge);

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

struct GridChunk
{
    std::vector<std::pair<size_t,size_t>> edges;
};

class CollisionCore // Main Collisions controller. 
{
private:
    // Array of actual points of all world edges.
    std::vector<Vector2> points;
    // Cells dividing the world into chunks of objects and edges.
    std::vector<GridChunk> chunks;
    // Map from pointer of object to that object's CollisionProperties component.
    std::map<const ICollideableLogic*, CollisionProperties*> objectToCollider;

    // Used to build grid and identify where objects are within it for later optimisation.
    int sizeX;
    int sizeY;
    int cols;
    int rows;

    // Class variable to check if CollisionCore object already exists.
    static inline bool exists = false;

    // Private constructor.
    CollisionCore(const World& world, Vector2 chunkSize);

    // Custom function for collisions.
    bool checkCollisionLineRec(Vector2 p1, Vector2 p2, Rectangle rec);

    // Private helper functions.
    void buildGrid(const World& world);
    bool checkCollisions(const Shape& shape1, const ObjectTransform& transform1, std::pair<size_t, size_t> edge);


public:
    // Public factory.
    static std::unique_ptr<CollisionCore> makeCollisionCore(const World& world, Vector2 chunkSize);

    // Public destructor redifined.
    ~CollisionCore() { exists = false; }

    // Simple Getters and Setters.
    void addMoveable(const ICollideableLogic& object, CollisionProperties& properties);

    // Clear function to clear all objects last frame collision status.
    void clear();

    // Update function to check all objects collision status this frame.
    void update(const std::vector<myQueries::CollisionPacket>& packets);
};