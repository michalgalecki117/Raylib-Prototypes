#pragma once
#include "raylib.h"
#include <memory>
#include <vector>
#include <cmath>
#include <algorithm>
#include "CDT/CDT.h"

class Shape // Shape Interface
{
public:
    // Set default destructor just in case.
    virtual ~Shape() = default;
    
    // Purely virtual functions for shapes to inherit.
    // Contract to be implemented by all implementations.
    virtual Vector2 getMiddle() const = 0;
    virtual float getMaxDistance() const = 0;

    // Shape factories.
    static std::unique_ptr<Shape> makeCircle(float radius);
    static std::unique_ptr<Shape> makeCircle(float radius, Vector2 middle);
    static std::unique_ptr<Shape> makeRectangle(Vector2 size);
    static std::unique_ptr<Shape> makeRectangle(Vector2 size, Vector2 middle);
    static std::unique_ptr<Shape> makeTriangle(Vector2 pos1, Vector2 pos2, Vector2 pos3);
    static std::unique_ptr<Shape> makeLine(Vector2 pos1, Vector2 pos2);
    static std::unique_ptr<Shape> makePolygon(std::vector<Vector2> vertices);

    // Helper functions.
    static float calculateDistance(Vector2 startPos, Vector2 endPos);
};

// Implementation of Shape interface, Circle class.
class TCircle : public Shape
{
private:
    // By itself, a circle shape only has it's radius.
    float radius;
    // And a middle point.
    Vector2 middle;

    // Keeping the constructor private.
    // Only the interface factory method can create a new Circle.
    TCircle(float radius, Vector2 middle)
        : radius(radius), middle(middle) {}

    // Permit access to constructor only to Shape factory.
    friend std::unique_ptr<Shape> Shape::makeCircle(float radius);
    friend std::unique_ptr<Shape> Shape::makeCircle(float radius, Vector2 middle);

public:
    // Simple Getters and Setters.
    float getRadius() const { return radius; }
    void setRadius(float newRadius);
    Vector2 getMiddle() const override { return middle; }
    float getMaxDistance() const override { return radius; }
};

// Implementation of Shape interface, Rectangle class.
class TRectangle : public Shape
{
private:
    // By itself, a rectangle shape only has it's size vector.
    Vector2 size;
    // We also store the middle point and max distance to it's outer points.
    Vector2 middle;
    float maxDistance;
    
    // Keeping the constructor private.
    // Only the interface factory method can create a new Rectangle.
    TRectangle(Vector2 size, Vector2 middle, float maxDistance)
        : size(size), middle(middle), maxDistance(maxDistance)
    {}

    // Permit access to constructor only to Shape factory.
    friend std::unique_ptr<Shape> Shape::makeRectangle(Vector2 size);
    friend std::unique_ptr<Shape> Shape::makeRectangle(Vector2 size, Vector2 middle);

public:
    // Simple Getters and Setters.
    Vector2 getMiddle() const override { return middle; }
    float getMaxDistance() const override { return maxDistance; }
    Vector2 getSize() const { return size; }
    void setSize(Vector2 newSize);
};

// Implementation of Shape interface, Triangle class.
class TTriangle : public Shape
{
private:
    // By itself, a triangle shape only has it's 3 vertices.
    Vector2 pos1;
    Vector2 pos2;
    Vector2 pos3;

    // We also store the middle point and max distance to it's outer points.
    Vector2 middle;
    float maxDistance;

    // Keeping the constructor private.
    // Only the interface factory method can create a new Triangle.
    TTriangle(Vector2 pos1, Vector2 pos2, Vector2 pos3);

    // Permit access to constructor only to Shape factory.
    friend std::unique_ptr<Shape> Shape::makeTriangle(Vector2 pos1, Vector2 pos2, Vector2 pos3);

public:
    // Simple Getters and Setters.
    std::vector<Vector2> getVertices() const { return {pos1, pos2, pos3}; }
    Vector2 getMiddle() const override { return middle; }
    float getMaxDistance() const override { return maxDistance; }
    void setVertices(std::vector<Vector2> newVertices);
};

// Implementation of Shape interface, Line class.
class TLine : public Shape
{
private:
    // By itself, a line shape only has it's 2 vertices.
    Vector2 pos1;
    Vector2 pos2;

    // We also store the middle point and max distance to it's outer points.
    Vector2 middle;
    float maxDistance;

    // Keeping the constructor private.
    // Only the interface factory method can create a new Line.
    TLine(Vector2 pos1, Vector2 pos2);

    // Permit access to constructor only to Shape factory.
    friend std::unique_ptr<Shape> Shape::makeLine(Vector2 pos1, Vector2 pos2);

public:
    // Simple Getters and Setters.
    std::vector<Vector2> getVertices() const { return {pos1, pos2}; }
    Vector2 getMiddle() const override { return middle; }
    float getMaxDistance() const override { return maxDistance; }
    void setVertices(std::vector<Vector2> vertices);
};

// Implementation of Shape interface, Polygon class.
class TPolygon : public Shape
{
private:
    // And also the set of triangle corners.
    std::vector<CDT::V2d<double>> points;
    // Vector to store our mesh triangles in.
    std::vector<CDT::Triangle> triangles;

    // We also store the middle point and max distance to it's outer points.
    Vector2 middle;
    float maxDistance;

    // Keeping the constructor private.
    // Only the interface factory method can create a new Polygon.
    TPolygon(std::vector<CDT::V2d<double>> points, std::vector<CDT::Triangle> triangles, Vector2 middle, float maxDistance)
        :  points(points), triangles(triangles), middle(middle), maxDistance(maxDistance)
    {}

    // Permit access to constructor only to Shape factory.
    friend std::unique_ptr<Shape> Shape::makePolygon(std::vector<Vector2> vertices);

public:
    // Simple Getters and Setters.
    std::vector<CDT::Triangle> getTriangles() const { return triangles; }
    std::vector<CDT::V2d<double>> getPoints() const { return points; }
    Vector2 getMiddle() const override { return middle; }
    float getMaxDistance() const override { return maxDistance; }
};