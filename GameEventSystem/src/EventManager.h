#pragma once
#include "Event.h"
#include "EventListener.h"
#include <vector>
#include <unordered_map>
#include <memory>
#include <queue>
#include <mutex>
#include <algorithm>

// 이벤트 관리자 (싱글톤)
class EventManager {
private:
    // 이벤트 타입별 리스너 맵
    std::unordered_map<EventType, std::vector<IEventListener*>> listeners;

    // 대기 중인 이벤트 큐
    std::queue<std::shared_ptr<Event>> eventQueue;

    // 스레드 안전성을 위한 뮤텍스
    std::mutex mutex;

    // 싱글톤 인스턴스
    static EventManager* instance;

    EventManager() = default;

public:
    // 싱글톤 인스턴스 획득
    static EventManager& GetInstance() {
        if (!instance) {
            instance = new EventManager();
        }
        return *instance;
    }

    // 리스너 등록
    void Subscribe(EventType type, IEventListener* listener) {
        std::lock_guard<std::mutex> lock(mutex);
        listeners[type].push_back(listener);
    }

    // 리스너 등록 해제
    void Unsubscribe(EventType type, IEventListener* listener) {
        std::lock_guard<std::mutex> lock(mutex);
        auto& listenerList = listeners[type];
        listenerList.erase(
            std::remove(listenerList.begin(), listenerList.end(), listener),
            listenerList.end()
        );
    }

    // 즉시 이벤트 발생 (동기)
    void TriggerEvent(const Event& event) {
        std::lock_guard<std::mutex> lock(mutex);
        auto it = listeners.find(event.GetType());
        if (it != listeners.end()) {
            for (auto* listener : it->second) {
                listener->OnEvent(event);
                if (event.IsHandled()) {
                    break; // 이벤트가 처리되면 전파 중지
                }
            }
        }
    }

    // 이벤트를 큐에 추가 (비동기)
    void QueueEvent(std::shared_ptr<Event> event) {
        std::lock_guard<std::mutex> lock(mutex);
        eventQueue.push(event);
    }

    // 큐에 있는 모든 이벤트 처리
    void ProcessEvents() {
        std::lock_guard<std::mutex> lock(mutex);
        while (!eventQueue.empty()) {
            auto event = eventQueue.front();
            eventQueue.pop();

            auto it = listeners.find(event->GetType());
            if (it != listeners.end()) {
                for (auto* listener : it->second) {
                    listener->OnEvent(*event);
                    if (event->IsHandled()) {
                        break;
                    }
                }
            }
        }
    }

    // 특정 이벤트 타입의 큐 비우기
    void ClearEventQueue() {
        std::lock_guard<std::mutex> lock(mutex);
        while (!eventQueue.empty()) {
            eventQueue.pop();
        }
    }

    // 모든 리스너 제거
    void ClearAllListeners() {
        std::lock_guard<std::mutex> lock(mutex);
        listeners.clear();
    }
};

// 정적 인스턴스 초기화
EventManager* EventManager::instance = nullptr;
