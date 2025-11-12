#pragma once
#include "Event.h"
#include <memory>

// 이벤트 리스너 인터페이스
class IEventListener {
public:
    virtual ~IEventListener() = default;

    // 이벤트 처리 메서드
    virtual void OnEvent(const Event& event) = 0;

    // 특정 이벤트 타입을 처리할 수 있는지 확인
    virtual bool CanHandle(EventType type) const = 0;
};

// 특정 이벤트 타입에 대한 템플릿 리스너
template<typename T>
class EventListener : public IEventListener {
public:
    virtual ~EventListener() = default;

    void OnEvent(const Event& event) override {
        if (const T* specificEvent = dynamic_cast<const T*>(&event)) {
            OnEventReceived(*specificEvent);
        }
    }

    // 파생 클래스에서 구현해야 하는 메서드
    virtual void OnEventReceived(const T& event) = 0;
};
