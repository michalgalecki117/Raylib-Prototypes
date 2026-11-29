```mermaid
---
config:
  layout: elk
  elk:
    mergeWorld: false
    nodePlacementStrategy: NETWORK_SIMPLEX
---
classDiagram
    direction TB

    class ICollideableLogic {
        <<Interface>>
        +getCollisionProperties() CollisionProperties
    }

    ICollideableLogic <|.. Player : implements
    ICollideableLogic <|.. Agent : implements

    class Player {
        -MovementCore movement
        -CollisionProperties colliderInfo
        +update()
    }
    
    Player *-- MovementCore : owns
    Player *-- CollisionProperties : owns
    Player --|> GameObject : inherits

    class Agent {
        -PathingCore pathing
        -MovementCore movement
        -CollisionProperties colliderInfo
        +update()
    }

    Agent *-- PathingCore : owns
    Agent *-- MovementCore : owns
    Agent *-- CollisionProperties : owns
    Agent --|> GameObject : inherits

    class CollisionProperties {
        -bool isColliding
        -vector~const *GameObject~ collidesWith
        +getParent() const ICollideableLogic&
    }

    CollisionProperties --> CollisionCore : depends on  

    class ObjectTransform {
        -Vector2 position
        -float rotation
        -float scale
    }

    class MovementCore {
        -float speed
        -float direction
        +attempt() CollisionPacket
        +update()
    }

    MovementCore --> CollisionCore : queries

    class PathingCore {
        -Navmesh& navmesh
        +generatePath(Vector2 targetPosition)
    }

    PathingCore --> Navmesh : references

    class GameObject {
        -unique_ptr~IDrawable~ renderer
        -Texture2D texture
        -unique_ptr~IShape~ collisionShape
        -ObjectTransform transform
        -bool collider
        -bool overrideTerrain
        +makeGameObject(collisionShape, transform...) GameObject
    }

    GameObject *-- IDrawable : owns
    GameObject *-- IShape : owns
    GameObject *-- ObjectTransform : owns

    class WorldGen {
        -Perlin perlin
        -World world
        -map<float, Navmesh> meshes
        +makeNew(seed, scale, persistence, threshold, dimensions, cellSize)
        +reset(seed, scale, persistence, threshold)
        +getNavmesh(float key) const Navmesh&
    }

    WorldGen *-- Perlin : owns
    WorldGen *-- World : owns
    WorldGen *-- Navmesh : owns

    class Navmesh {
        -const World& world
        -vector~CDT::Triangle~ triangles
        -vector~CDT::V2d~double~~ points
        -int version
        -int lastSeenVersion
        -getVectorFromV2d(CDT::V2d<double> v2d) const Vector2
        -getV2dFromVector(Vector2 vector) const CDT::V2d<double>
        -generateMeshFromWorld()
        +makeNavmesh(const World& world) Navmesh
        +update()
    }

    Navmesh --> World : depends on

    class CollisionCore {
        -vector~vector~const *GameObject~~ chunks
        -map~const *GameObject, CollisionProperties&~ objectToCollider
        -vector~CollisionPacket~ collisionQueue
        -buildGrid()
        -checkCollisions(const Shape& shape1, const ObjectTransform& transform1) bool
        -checkCollisions(shape1, transform1, shape2, transform2) bool
        +makeCollisionCore(const World&) CollisionCore
        +update()
    }

    CollisionCore --> World : depends on
    CollisionCore --> CollisionPacket : uses

    class CollisionPacket {
        <<struct>>
        +const bool intent
        +const Transform targetTransform
        +const ICollideableLogic&
    }

    class World {
        -Perlin& perlin
        -vector~Vector2~ points
        -vector~pair~size_t,size_t~~ edges
        -float threshold
        -vector~GameObject~ obstacles
        -Vector2 dimensions
        -int cellSize
        -int version
        -int lastSeenVersion
        -interpolatePoints(p1, p2, v1, v2, dimensions) const Vector2
        -buildBorderSegments(pts, cornerA, cornerB, sortX)
        -addUniquePoint(Vector2 point, float epsilon) size_t
        -isInsideBorder(pt, minP, maxX, maxY) bool
        -generateEdgesFromNoise()
        +makeWorld(perlin, threshold, dimensions, cellSize) World
        +update()
    }

    World o-- GameObject : has
    World --> Perlin : depends on

    class Perlin {        
        -siv::PerlinNoise m_perlin
        -uint32_t seed
        -double scale
        -double persistence
        -int version
        +sampleNoise(int, int) double
    }

    class IDrawable {
        <<Interface>>
        +draw(const ObjectTransform& transform)
    }

    class ShapeDrawer {
        -Color color
        -const IShape& shape 
        +draw(const ObjectTransform& transform)
    }

    ShapeDrawer --> IShape : references

    class TextureDrawer {
        -const Texture2d& texture
        +draw(const ObjectTransform& transform)
    }

    IDrawable <|.. ShapeDrawer : implements
    IDrawable <|.. TextureDrawer : implements

    class IShape {
        <<Interface>>
        +getMiddle() Vector2
        +getMaxDistance() float
        static makeShape(shapePoints) unique_ptr<IShape>
    }

    class TCircle {
        -float radius
        -Vector middle
    }

    class TRectangle {
        -Vector2 size
        -Vector2 middle
        -float maxDistance
    }

    class TLine {
        -Vector2 pos1
        -Vector2 pos2
        -Vector2 middle
        -float maxDistance
    }

    class TTriangle {
        -Vector2 pos1
        -Vector2 pos2
        -Vector2 pos3
        -Vector2 middle
        -float maxDistance
    }

    class TPolygon {
        -std::vector<CDT::V2d<double>> points
        -std::vector<CDT::Triangle> triangles
        -Vector2 middle
        -float maxDistance
    }

    IShape <|.. TCircle : implements
    IShape <|.. TRectangle : implements
    IShape <|.. TPolygon : implements
    IShape <|.. TTriangle : implements
    IShape <|.. TLine : implements

    class TextureGenerator {
        -map<float, Color> pattern
        -const int width
        -const int height
        -getColorForNoise(double noise) const Color
        +static makeGenerator(pattern, dimensions) TextureGenerator
        +GenerateTexture() Texture2D
    }

    TextureGenerator --> Perlin : depends on