#pragma once
#include <string>
#include <chrono>

// 기본 이벤트 타입 열거형
enum class EventType {
    PLAYER_JOINED,
    PLAYER_LEFT,
    PLAYER_DAMAGED,
    PLAYER_HEALED,
    PLAYER_DIED,
    ITEM_PICKED,
    ITEM_DROPPED,
    ENEMY_SPAWNED,
    ENEMY_DEFEATED,
    GAME_STARTED,
    GAME_ENDED,
    CUSTOM
};

// 이벤트 베이스 클래스
class Event {
protected:
    EventType type;
    std::chrono::system_clock::time_point timestamp;
    bool handled;

public:
    Event(EventType eventType)
        : type(eventType),
          timestamp(std::chrono::system_clock::now()),
          handled(false) {}

    virtual ~Event() = default;

    EventType GetType() const { return type; }

    std::chrono::system_clock::time_point GetTimestamp() const {
        return timestamp;
    }

    bool IsHandled() const { return handled; }
    void SetHandled(bool value) { handled = value; }

    virtual std::string ToString() const {
        return "Event[type=" + std::to_string(static_cast<int>(type)) + "]";
    }
};
