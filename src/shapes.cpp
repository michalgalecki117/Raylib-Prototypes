#include "shapes.h"


//-------------------------------------------------------------------------------------------------------------------------------
// Shape Class. 
//-------------------------------------------------------------------------------------------------------------------------------

float Shape::calculateDistance(Vector2 startPos, Vector2 endPos) 
{
    return hypot(startPos.x - endPos.x, startPos.y - endPos.y);
}


//-------------------------------------------------------------------------------------------------------------------------------
// TCircle Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Public factories.
std::unique_ptr<Shape> Shape::makeCircle(float radius) 
{
    return std::unique_ptr<Shape>(makeCircle(radius, {0.0f,0.0f}));
}

std::unique_ptr<Shape> Shape::makeCircle(float radius, Vector2 middle) 
{
    return std::unique_ptr<Shape>(new TCircle(radius, middle));
}

// Simple Getters and Setters.
void TCircle::setRadius(float newRadius)
{ 
    if (newRadius > 0) 
    { 
        radius = newRadius; 
    } 
}


//-------------------------------------------------------------------------------------------------------------------------------
// TRectangle Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Public factories.
std::unique_ptr<Shape> Shape::makeRectangle(Vector2 size) 
{
    return std::unique_ptr<Shape>(makeRectangle(size, {0.0f,0.0f}));
}

std::unique_ptr<Shape> Shape::makeRectangle(Vector2 size, Vector2 middle) 
{
    float maxDistance = hypot(size.x / 2.0f, size.y / 2.0f);
    return std::unique_ptr<Shape>(new TRectangle(size, middle, maxDistance));
}

// Simple Getters and Setters.
void TRectangle::setSize(Vector2 newSize)
{ 
    if (newSize.x > 0 && newSize.y > 0)
    { 
        size = newSize; 
        maxDistance = hypot(size.x / 2.0f, size.y / 2.0f);
    } 
}


//-------------------------------------------------------------------------------------------------------------------------------
// TTriangle Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Private constructor.
TTriangle::TTriangle(Vector2 pos1, Vector2 pos2, Vector2 pos3)
    : pos1(pos1), pos2(pos2), pos3(pos3)
{
    middle = {
        (pos1.x + pos2.x + pos3.x) / 3.0f,
        (pos1.y + pos2.y + pos3.y) / 3.0f
    };

    maxDistance = std::max({
        calculateDistance(middle,pos1),
        calculateDistance(middle,pos2),
        calculateDistance(middle,pos3)}
    );
}

// Public factories.
std::unique_ptr<Shape> Shape::makeTriangle(Vector2 pos1, Vector2 pos2, Vector2 pos3) 
{
    return std::unique_ptr<Shape>(new TTriangle(pos1, pos2, pos3));
}

// Simple Getters and Setters.
void TTriangle::setVertices(std::vector<Vector2> newVertices)
{
    pos1 = newVertices[0];
    pos2 = newVertices[1];
    pos3 = newVertices[2];
    
    middle = {
        (pos1.x + pos2.x + pos3.x) / 3.0f,
        (pos1.y + pos2.y + pos3.y) / 3.0f
    };
    
    maxDistance = std::max({
        calculateDistance(middle,pos1),
        calculateDistance(middle,pos2),
        calculateDistance(middle,pos3)}
    );
}


//-------------------------------------------------------------------------------------------------------------------------------
// TLine Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Private constructor.
TLine::TLine(Vector2 pos1, Vector2 pos2)
    : pos1(pos1), pos2(pos2)
{
    middle = {
        (pos1.x + pos2.x) / 2.0f,
        (pos1.y + pos2.y) / 2.0f
    };

    maxDistance = std::max({
        calculateDistance(middle,pos1),
        calculateDistance(middle,pos2)}
    );
}

// Public factories.
std::unique_ptr<Shape> Shape::makeLine(Vector2 pos1, Vector2 pos2) 
{
    return std::unique_ptr<Shape>(new TLine(pos1, pos2));
}

// Simple Getters and Setters.
void TLine::setVertices(std::vector<Vector2> vertices)
{
    pos1 = vertices[0];
    pos2 = vertices[1];
    middle = {
        (pos1.x + pos2.x) / 2.0f,
        (pos1.y + pos2.y) / 2.0f
    };

    maxDistance = std::max({
        calculateDistance(middle,pos1),
        calculateDistance(middle,pos2)}
    );
}


//-------------------------------------------------------------------------------------------------------------------------------
// TPolygon Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Public factories.
std::unique_ptr<Shape> Shape::makePolygon(std::vector<Vector2> vertices) 
{
    // Vector to hold points of cdt format.
    std::vector<CDT::V2d<double>> cdtPoints;

    // Vector to hold edges of cdt format.
    std::vector<CDT::Edge> edges;

    // Temporary values for calculating middle.
    float sumX = 0.0f;
    float sumY = 0.0f;

    // For calculating the maxDistance from middle to all vertices.
    float maxDistance = 0.0f;
    float temp;

    for (const Vector2& point : vertices) 
    {
        sumX += point.x;
        sumY += point.y;
    }

    sumX = static_cast<float>(sumX) / static_cast<float>(vertices.size());
    sumY = static_cast<float>(sumY) / static_cast<float>(vertices.size());

    // Middle position calculation.
    Vector2 middle = {sumX, sumY};

    // Calculate maxDistance.
    for (const Vector2& point : vertices) 
    {
        temp = calculateDistance(middle, point);
        if (temp > maxDistance) { maxDistance = temp; }
    }

    // Convert all Vector2 vertices into CDT vectors.
    for (const Vector2& point : vertices) 
    {   
        cdtPoints.push_back({
        static_cast<double>(point.x)
        ,static_cast<double>(point.y)
        });
    }

    // Construct shape contours by connecting each point to the next as edges.
    size_t size = cdtPoints.size();
    for (size_t i = 0; i < size; i++) 
    {
        CDT::VertInd a = static_cast<CDT::VertInd>(i);
        CDT::VertInd b = static_cast<CDT::VertInd>((i + 1) % size);
        edges.push_back({a, b}); 
    }

    // Initialising CDT triangulation.
    CDT::Triangulation<double> cdt;
    cdt.insertVertices(cdtPoints);
    cdt.insertEdges(edges);
    cdt.eraseOuterTrianglesAndHoles();

    // Fill mesh with unconstrained delaunay triangulation.
    // I.E triangles to connect all edges.
    std::vector<CDT::V2d<double>> points = cdt.vertices;
    std::vector<CDT::Triangle> triangles = cdt.triangles;
    
    return std::unique_ptr<Shape>(new TPolygon(points, triangles, middle, maxDistance));
}

// Simple Getters and Setters.