#pragma once
#include "raylib.h"
#include <string>

class GameObject {
public:
    explicit GameObject(float x, float y, float width, float height,
                        Color color = WHITE, std::string tag = "object")
        : position{x, y}, size{width, height}, color(color), tag(std::move(tag)),
          active(true) {}

    virtual ~GameObject() = default;
    virtual void update(float dt) {}

    Vector2     getPosition() const { return position; }
    Vector2     getSize()     const { return size; }
    Color       getColor()    const { return color; }
    Rectangle   getRect()     const { return {position.x, position.y, size.x, size.y}; }
    const std::string& getTag() const { return tag; }

    bool isActive() const        { return active; }
    void setActive(bool a)       { active = a; }
    void setPosition(Vector2 p)  { position = p; }
    void setColor(Color c)       { color = c; }

protected:
    Vector2     position;
    Vector2     size;
    Color       color;
    std::string tag;
    bool        active;
};
