#include "player.h"

//-------------------------------------------------------------------------------------------------------------------------------
// MovementCore Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Private constructor.
MovementCore::MovementCore(ObjectTransform& transform)
    : transform(transform), speed(0.0f), direction(0.0f), targetDirection(0.0f)
{}

// Public factories.
MovementCore MovementCore::makeMovementCore(ObjectTransform& transform) 
{
    return MovementCore(transform);
}

void MovementCore::setSpeed(float speed) 
{
    if (speed >= 0.0f) {this->speed = speed;}
}

void MovementCore::setTargetDirectionDegrees(float direction) 
{
    // Ensure degrees positive and modulo 360.
    float degrees = fmod(direction, 360.0f);
    if (degrees < 0.0f) degrees += 360.0f;

    this->targetDirection = degrees * (PI / 180.0f);
}

void MovementCore::setTargetRotationDegrees(float rotation) 
{
    // Ensure degrees positive and modulo 360.
    float degrees = fmod(rotation, 360.0f);
    if (degrees < 0.0f) degrees += 360.0f;

    this->targetRotation = degrees * (PI / 180.0f);
}

// Attempt movement, send query to CollisionCore to check collisions first.
myQueries::CollisionPacket MovementCore::attempt(const ICollideableLogic& object) 
{
    // Initialising the query.
    bool intent;
    
    // Get current transform properties of object.
    Vector2 position = transform.getPosition();
    float rotation = transform.getRotationRad();

    // Calculate movement change based on direction and speed.
    float deltaX = std::cos(direction) * speed;
    float deltaY = std::sin(direction) * speed;

    // Temporary variable for moving targetPosition of targetTransform.
    Vector2 targetPosition = position;

    // Build initial targetTransform.
    ObjectTransform targetTransform = ObjectTransform(position, rotation, 1.0f);

    // If the object indeed is in movement...
    if (speed > 0.05f) 
    {
        // Intent is true.
        intent = true;
        // And target transform is changed to targetPosition.
        targetPosition.x += deltaX;
        targetPosition.y += deltaY;
        targetTransform.setPosition(targetPosition);
        targetTransform.setRotationRad(targetRotation);
    }
    else if (std::fabs(rotation - targetRotation) > 0.01f) 
    {
        // Intent is true.
        intent = true;
        // And target transform is changed to targetRotation.
        targetTransform.setRotationRad(targetRotation);
    }
    else { intent = false; }

    myQueries::CollisionPacket query = {intent, targetTransform, &object};
    return query;
}

/*
Moveable object update function.
Updates object position and speed every frame regardless of input.
Further cancels out object movement in case of collision with different objects.
*/
void MovementCore::update() 
{
    // Get current transform properties of object.
    Vector2 position = transform.getPosition();

    // Calculate movement change based on direction and speed.
    float deltaX = std::cos(direction) * speed;
    float deltaY = std::sin(direction) * speed;

    // Smooth out rotation.
    if (speed > 0.5f)
    {
        // Calculate the difference in direction, between current and target.
        float difference = fmod(targetDirection - direction + 3.0f * PI, 2.0f * PI);
        // Ensure difference rotates the shortest way. Not always to the right or left.
        if (difference < 0.0f) { difference += 2.0f * PI; }
        difference -= PI;
        if (std::fabs(difference) < (0.95f * PI))
        {
            // Smooth out the transition over time by only rotating a fraction of the difference.
            direction += (difference * 0.20f);
        }
        // Or switch to target direction if the difference is too large.
        else { direction = targetDirection; }
    }
    // Ignore smoothing out under very low speeds.
    else
    {
        // Directly set the new target_direction as the current direction.
        direction = targetDirection;
    }

    position.x += deltaX;
    position.y += deltaY;

    transform.setPosition(position);
    transform.setRotationRad(targetRotation);

    // Decrease the speed every frame.
    speed *= 0.9f;
    // Also clamp it near 0 values.
    if (speed <= 0.1f) { speed = 0.0f; }
}

void MovementCore::update(const CollisionProperties& collisionProperties) 
{
    // Get current transform properties of object.
    Vector2 position = transform.getPosition();

    // Calculate movement change based on direction and speed.
    float deltaX = std::cos(direction) * speed;
    float deltaY = std::sin(direction) * speed;

    // Smooth out rotation.
    if (speed > 0.5f)
    {
        // Calculate the difference in direction, between current and target.
        float difference = fmod(targetDirection - direction + 3.0f * PI, 2.0f * PI);
        // Ensure difference rotates the shortest way. Not always to the right or left.
        if (difference < 0.0f) { difference += 2.0f * PI; }
        difference -= PI;
        if (std::fabs(difference) < (0.95f * PI))
        {
            // Smooth out the transition over time by only rotating a fraction of the difference.
            direction += (difference * 0.20f);
        }
        // Or switch to target direction if the difference is too large.
        else { direction = targetDirection; }
    }
    // Ignore smoothing out under very low speeds.
    else 
    {
        // Directly set the new target_direction as the current direction.
        direction = targetDirection;
    }

    position.x += deltaX;
    position.y += deltaY;

    if (!collisionProperties.getIsColliding()) 
    {
        transform.setPosition(position);
        transform.setRotationRad(targetRotation);
    }

    // Decrease the speed every frame.
    speed *= 0.9f;
    // Also clamp it near 0 values.
    if (speed <= 0.1f) { speed = 0.0f; }
}

//-------------------------------------------------------------------------------------------------------------------------------
// Player Class. 
//-------------------------------------------------------------------------------------------------------------------------------

// Constructor with variables.
Player::Player(
    std::unique_ptr<Drawable> renderer, 
    std::unique_ptr<Shape> collisionShape, 
    ObjectTransform transform) 
        : GameObject(std::move(renderer),std::move(collisionShape),transform),
        movement(MovementCore::makeMovementCore(this->transform)),
        collisionProperties(CollisionProperties::makeCollisionProperties())
    {};

// Factory.
std::unique_ptr<Player> Player::makePlayer(std::unique_ptr<Shape> collisionShape, ObjectTransform transform, Color color)
{
    if (exists) { return nullptr; }
    exists = true;
    // Creating a renderer using the Drawable interface factory.
    std::unique_ptr<Drawable> renderer =  Drawable::makeDrawer(color, *collisionShape);

    // Call the actual private constructor.
    return std::unique_ptr<Player>(new Player(std::move(renderer),std::move(collisionShape), transform));
}
// Factory with a Texture2D texture.
std::unique_ptr<Player> Player::makePlayer(Texture2D texture, std::unique_ptr<Shape> collisionShape, ObjectTransform transform)
{
    if (exists) { return nullptr;}
    // Creating a renderer using the Drawable interface factory.
    std::unique_ptr<Drawable> renderer =  Drawable::makeDrawer(texture);
    // Call the actual private constructor.
    exists = true;
    return std::unique_ptr<Player>(new Player(std::move(renderer), std::move(collisionShape), transform));
}

myQueries::CollisionPacket Player::attempt() 
{
    return movement.attempt(
        static_cast<const ICollideableLogic&>(*this)
    );
}

void Player::draw() 
{
    GameObject::draw();
}