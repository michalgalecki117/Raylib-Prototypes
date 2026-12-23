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
    isColliding = true;
}

void CollisionProperties::addCollider(const std::pair<Vector2, Vector2>& edge) 
{
    collidesWithEdges.push_back(edge);
    isColliding = true;
}

// Clear function to clear out collision queue each frame.
void CollisionProperties::clear() 
{
    isColliding = false;
    collidesWith.clear();
    collidesWithEdges.clear();
}

//-------------------------------------------------------------------------------------------------------------------------------
// CollisionCore Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Private constructor.
CollisionCore::CollisionCore(const World& world, Vector2 chunkSize) 
    : points(world.getUniquePoints())
{
    // Get dimensions from world to check chunk divisibility.
    Vector2 dimensions = world.getDimensions();
    int dimX = static_cast<int>(dimensions.x);
    int dimY = static_cast<int>(dimensions.y);
    int chunkX = static_cast<int>(chunkSize.x);
    int chunkY = static_cast<int>(chunkSize.y);

    // Initialise the size of each chunk.
    sizeX = static_cast<int>((dimX % chunkX != 0) ? chunkX : std::gcd(dimX, chunkX));
    sizeY = static_cast<int>((dimY % chunkY != 0) ? chunkY : std::gcd(dimY, chunkY));

    // Get the amount of cells.
    rows = static_cast<int>(dimensions.y) / sizeY;
    cols = static_cast<int>(dimensions.x) / sizeX;

    // Finally build out the actual chunk grid.
    buildGrid(world);
}

// Returns true if line collides with rectangle, false otherwise.
bool CheckCollisionLineRec(Vector2 p1, Vector2 p2, Rectangle rec)
{
    // First check if either of the points of the line are within the rectangle.
    if (CheckCollisionPointRec(p1, rec) || CheckCollisionPointRec(p2, rec))
    {
        return true;
    }

    // Then calculate the four corners of the rectangle as points.
    Vector2 topLeft     = { rec.x, rec.y };
    Vector2 topRight    = { rec.x + rec.width, rec.y };
    Vector2 bottomRight = { rec.x + rec.width, rec.y + rec.height };
    Vector2 bottomLeft  = { rec.x, rec.y + rec.height };

    // And finally see if the tested line intersects any of the rectangle borders.
    if (
        CheckCollisionLines(p1, p2, topLeft, topRight, nullptr) ||
        CheckCollisionLines(p1, p2, topRight, bottomRight, nullptr) ||
        CheckCollisionLines(p1, p2, bottomRight, bottomLeft, nullptr) ||
        CheckCollisionLines(p1, p2, bottomLeft, topLeft, nullptr)
    ) { return true; }
    // False if no collisions detected at all.
    return false;
}

// Private helper functions.
void CollisionCore::buildGrid(const World& world) 
{    
    // Grab edges from world.
    const std::vector<std::pair<size_t, size_t>>& edges = world.getEdges();

    // Temp values to store edge bounding boxes.
    float minX;
    float minY;
    float maxX;
    float maxY;
    // And temporary points questioned.
    Vector2 p1;
    Vector2 p2;

    // Potential candidate chunks for each edge.
    int minCol;
    int minRow;
    int maxCol;
    int maxRow;

    // Reserve memory in advance. 
    chunks.resize(rows * cols);

    for ( auto& edge : edges) 
    {
        // Grab the actual two real points making up the edge.
        p1 = points[edge.first];
        p2 = points[edge.second];

        // Calculate their bounding box.
        minX = std::min({p1.x, p2.x});
        minY = std::min({p1.y, p2.y});
        maxX = std::max({p1.x, p2.x});
        maxY = std::max({p1.y, p2.y});

        // Extract from that the minimum and maximum possible chunks.
        // That any given edge can be in.
        minCol = static_cast<int>(std::floor(minX / sizeX));
        minRow = static_cast<int>(std::floor(minY / sizeY));
        maxCol = static_cast<int>(std::ceil(maxX / sizeX));
        maxRow = static_cast<int>(std::ceil(maxY / sizeY));

        // Ensure min and max beween 0 and rows/cols -1.
        // For example with a line along x = 0 would try minCol = -1.
        minCol = std::clamp(minCol, 0, cols - 1);
        maxCol = std::clamp(maxCol, 0, cols - 1);
        minRow = std::clamp(minRow, 0, rows - 1);
        maxRow = std::clamp(maxRow, 0, rows - 1);

        for (int row = minRow; row <= maxRow; row++) 
        {
            for (int col = minCol; col <= maxCol; col++) 
            {
                // Calculate the bounding box of every given chunk.
                // Ensure padding just in case to avoid missing points.
                Rectangle chunkRect = 
                {
                    static_cast<float>(col * sizeX - 1),
                    static_cast<float>(row * sizeY - 1),
                    static_cast<float>(sizeX + 2),
                    static_cast<float>(sizeY + 2)
                };

                // Then simply check if the line is within said chunk.
                if (CheckCollisionLineRec(p1, p2, chunkRect)) 
                {
                    chunks[row * cols + col].edges.push_back(edge);
                }
            }
        }
    }
}

// Global function for checking collisions between a shape and a world edge.
// Returns true if collision detected, false otherwise.
// Requires the shape, the shape's transform and the edge to check against.
bool CollisionCore::checkCollisions(const Shape& shape1, const ObjectTransform& transform1, std::pair<size_t, size_t> edge) 
{
    Vector2 middle = shape1.getMiddle();
    Vector2 position = transform1.getPosition();
    float scale = transform1.getScale();
    float rotation = transform1.getRotationRad();

    float cosA = cos(rotation);
    float sinA = sin(rotation);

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

    // Dynamic cast to circle, if applicable.
    if (const auto* circle = dynamic_cast<const TCircle*>(&shape1)) 
    {
        // Delegate collision checking to raylib's CheckCollisionCircleLine function.
        return CheckCollisionCircleLine(position, circle->getRadius(), points[edge.first], points[edge.second]);
    }

    // Dynamic cast to rectangle, if applicable.
    if (const auto* rectangle = dynamic_cast<const TRectangle*>(&shape1))
    {
        const Vector2 size = rectangle->getSize();
        Vector2 topLeft = translateVertex({-size.x / 2.0f, -size.y / 2.0f});
        Vector2 topRight = translateVertex({size.x / 2.0f, -size.y / 2.0f});
        Vector2 bottomRight = translateVertex({size.x / 2.0f, size.y / 2.0f});
        Vector2 bottomLeft = translateVertex({-size.x / 2.0f, size.y / 2.0f});

        return (
            CheckCollisionLines(points[edge.first], points[edge.second], topLeft, topRight, nullptr) ||
            CheckCollisionLines(points[edge.first], points[edge.second], topRight, bottomRight, nullptr) ||
            CheckCollisionLines(points[edge.first], points[edge.second], bottomRight, bottomLeft, nullptr) ||
            CheckCollisionLines(points[edge.first], points[edge.second], bottomLeft, topLeft, nullptr) ||
            CheckCollisionPointTriangle(points[edge.first], topLeft, topRight, bottomRight) ||
            CheckCollisionPointTriangle(points[edge.second], topLeft, topRight, bottomRight) ||
            CheckCollisionPointTriangle(points[edge.first], topLeft, bottomRight, bottomLeft) ||
            CheckCollisionPointTriangle(points[edge.second], topLeft, bottomRight, bottomLeft)
        );
    }

    // Dynamic cast to triangle, if applicable.
    if (const auto* triangle = dynamic_cast<const TTriangle*>(&shape1))
    {
        // Delegate collision checking to raylib's CheckCollisionLines function.
        const std::vector<Vector2>& vertices = triangle->getVertices();
        Vector2 p1 = translateVertex(vertices[0]);
        Vector2 p2 = translateVertex(vertices[1]);
        Vector2 p3 = translateVertex(vertices[2]);

        return (
            CheckCollisionLines(points[edge.first], points[edge.second], p1, p2, nullptr) ||
            CheckCollisionLines(points[edge.first], points[edge.second], p2, p3, nullptr) ||
            CheckCollisionLines(points[edge.first], points[edge.second], p3, p1, nullptr) ||
            CheckCollisionPointTriangle(points[edge.first], p1, p2, p3) ||
            CheckCollisionPointTriangle(points[edge.second], p1, p2, p3)
        );
    }

    // Dynamic cast to polygon, if applicable.
    if (const auto* polygon = dynamic_cast<const TPolygon*>(&shape1))
    {
        // As polygon is made up of triangles, we can simply check each triangle for collisions.
        const std::vector<CDT::Triangle>& triangles = polygon->getTriangles();
        for (const CDT::Triangle& t : triangles) 
        {
            Vector2 p1 = translateVertex({static_cast<float>(polygon->getPoints()[t.vertices[0]].x), static_cast<float>(polygon->getPoints()[t.vertices[0]].y)});
            Vector2 p2 = translateVertex({static_cast<float>(polygon->getPoints()[t.vertices[1]].x), static_cast<float>(polygon->getPoints()[t.vertices[1]].y)});
            Vector2 p3 = translateVertex({static_cast<float>(polygon->getPoints()[t.vertices[2]].x), static_cast<float>(polygon->getPoints()[t.vertices[2]].y)});

            if (
                CheckCollisionLines(points[edge.first], points[edge.second], p1, p2, nullptr) ||
                CheckCollisionLines(points[edge.first], points[edge.second], p2, p3, nullptr) ||
                CheckCollisionLines(points[edge.first], points[edge.second], p3, p1, nullptr) ||
                CheckCollisionPointTriangle(points[edge.first], p1, p2, p3) ||
                CheckCollisionPointTriangle(points[edge.second], p1, p2, p3)
            ) { return true; }
        }
    }



return false;
}

// Public factory.
std::unique_ptr<CollisionCore> CollisionCore::makeCollisionCore(const World& world, Vector2 chunkSize) 
{
    if (exists) { return nullptr; }
    if (chunkSize.x <= 0.0f || chunkSize.y <= 0.0f) { return nullptr; }
    exists = true;
    return std::unique_ptr<CollisionCore>(new CollisionCore(world, chunkSize));
}

// Simple Getters and Setters.
void CollisionCore::addMoveable(const ICollideableLogic& object, CollisionProperties& properties) 
{
    // Insert new pair into map.
    objectToCollider.insert_or_assign(&object, &properties);
    
    // Find object's place in grid and insert.


}

// Clear function to clear all objects last frame collision status.
void CollisionCore::clear() 
{
    // For every key, value pair in objectToCollider map, 
    for(auto& [objectReference, objectProperties] : objectToCollider) 
    {
        // call the object's properties own clear, if exists.
        if (objectProperties != nullptr) { objectProperties->clear(); }
    }
}

// Update function to check all objects collision status this frame.
void CollisionCore::update(const std::vector<myQueries::CollisionPacket>& packets) 
{
    // Start by clearing previous frame's updates.
    clear();

    // Temporary map to deduplicate all unique collisions with world edges.
    std::map<const ICollideableLogic*, std::pair<Vector2, Vector2>> objectToLine;

    // And positional values aswell;
    float x;
    float y;


    // Go through every packet one by one.
    for (const auto& packet : packets) 
    {
        // Get the desired location, rotation and shape of requester.
        ObjectTransform t = packet.targetTransform;
        // Get the reference to the requester themselves.
        const ICollideableLogic* object = packet.object;
        // Ensure no invalid packet arrives.
        if (packet.intent == false || object == nullptr) { continue; }
        // Extract shape from requester.
        const Shape& shape = object->getGameObject().getShape();
        // Extract position from transform.
        x = t.getPosition().x;
        y = t.getPosition().y;

        // And max possible distance from middle of object.
        float maxDistance = shape.getMaxDistance();
        float s = t.getScale();
        maxDistance *= s;

        // Extract from that the minimum and maximum possible chunks.
        // That any given edge can be in.
        int minCol = static_cast<int>(std::floor((x - maxDistance) / sizeX));
        int minRow = static_cast<int>(std::floor((y - maxDistance) / sizeY));
        int maxCol = static_cast<int>(std::ceil((x + maxDistance) / sizeX));
        int maxRow = static_cast<int>(std::ceil((y + maxDistance) / sizeY));

        // Ensure min and max beween 0 and rows/cols -1.
        minCol = std::clamp(minCol, 0, cols - 1);
        maxCol = std::clamp(maxCol, 0, cols - 1);
        minRow = std::clamp(minRow, 0, rows - 1);
        maxRow = std::clamp(maxRow, 0, rows - 1);

        for (int row = minRow; row <= maxRow; row++) 
        {
            for (int col = minCol; col <= maxCol; col++) 
            {
                for (const auto& edge : chunks[row * cols + col].edges) 
                {
                    // Check collisions with every edge.
                    if (checkCollisions(shape, t, edge)) 
                    {
                        // If an edge does in fact collide, add it to map, keyed to requester.
                        objectToLine.insert_or_assign(object, std::pair<Vector2, Vector2>({points[edge.first],points[edge.second]}));
                    }
                }
            }
        }
    }

    // Once all packets have been cleared.
    // Loop through the map of requester to edge.
    for (auto& [objectRef, line] : objectToLine) 
    {
        // If a pair exists, there was a collision.
        if (objectRef != nullptr) 
        {
            // If the colliding object cares about having been collided with.
            // I.E, the object implements the ICollideableLogic interface,
            // and is therefore in objectToCollider map...
            auto it = objectToCollider.find(objectRef);
            if (it != objectToCollider.end() && it->second != nullptr) 
            {
                // Then and only then we can modify said object's collision properties to reflect their collisions.
                it->second->addCollider(line);
            }   
        }
    }
}