# 게임 서버 옵저버 이벤트 시스템

간단한 게임 서버에서 사용할 수 있는 옵저버 패턴 기반 이벤트 시스템입니다.

## 주요 기능

### 1. 이벤트 시스템 구성 요소

- **Event**: 모든 이벤트의 베이스 클래스
- **EventListener**: 이벤트를 수신하는 리스너 인터페이스
- **EventManager**: 이벤트 구독, 발행, 큐 관리를 담당하는 싱글톤 매니저

### 2. 지원하는 게임 이벤트

#### 플레이어 이벤트
- `PlayerJoinedEvent`: 플레이어가 게임에 참가
- `PlayerLeftEvent`: 플레이어가 게임을 떠남
- `PlayerDamagedEvent`: 플레이어가 피해를 입음
- `PlayerHealedEvent`: 플레이어가 회복됨
- `PlayerDiedEvent`: 플레이어가 사망

#### 아이템 이벤트
- `ItemPickedEvent`: 아이템 획득
- `ItemDroppedEvent`: 아이템 드롭

#### 적 이벤트
- `EnemySpawnedEvent`: 적 생성
- `EnemyDefeatedEvent`: 적 처치

#### 게임 상태 이벤트
- `GameStartedEvent`: 게임 시작
- `GameEndedEvent`: 게임 종료

### 3. 이벤트 처리 방식

#### 동기 처리 (즉시 실행)
```cpp
PlayerJoinedEvent event(1, "Player1");
EventManager::GetInstance().TriggerEvent(event);
```

#### 비동기 처리 (큐 사용)
```cpp
auto event = std::make_shared<PlayerJoinedEvent>(1, "Player1");
EventManager::GetInstance().QueueEvent(event);

// 나중에 처리
EventManager::GetInstance().ProcessEvents();
```

## 사용 예제

### 1. 기본 사용법

```cpp
#include "Event.h"
#include "EventManager.h"
#include "GameEvents.h"

// 1. 리스너 생성
class MyGameSystem : public IEventListener {
public:
    void OnEvent(const Event& event) override {
        if (event.GetType() == EventType::PLAYER_JOINED) {
            auto& joinEvent = static_cast<const PlayerJoinedEvent&>(event);
            std::cout << joinEvent.GetPlayerName() << " joined!" << std::endl;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_JOINED;
    }
};

// 2. 이벤트 매니저에 등록
MyGameSystem gameSystem;
EventManager::GetInstance().Subscribe(EventType::PLAYER_JOINED, &gameSystem);

// 3. 이벤트 발생
PlayerJoinedEvent event(1, "Hero");
EventManager::GetInstance().TriggerEvent(event);
```

### 2. 여러 시스템에서 이벤트 수신

```cpp
// 로깅 시스템
class LoggingSystem : public IEventListener {
    void OnEvent(const Event& event) override {
        std::cout << "[LOG] " << event.ToString() << std::endl;
    }
    bool CanHandle(EventType type) const override { return true; }
};

// 통계 시스템
class StatsSystem : public IEventListener {
    void OnEvent(const Event& event) override {
        // 통계 수집
    }
    bool CanHandle(EventType type) const override { return true; }
};

// 두 시스템 모두 같은 이벤트를 받음
LoggingSystem logger;
StatsSystem stats;

EventManager& mgr = EventManager::GetInstance();
mgr.Subscribe(EventType::PLAYER_DAMAGED, &logger);
mgr.Subscribe(EventType::PLAYER_DAMAGED, &stats);
```

## 실제 게임 서버 적용 시나리오

### 1. 로깅 시스템
모든 게임 이벤트를 로그 파일에 기록하여 디버깅 및 분석에 활용

### 2. 통계 시스템
플레이어의 킬/데스/데미지 등을 추적하여 랭킹 시스템 구현

### 3. 알림 시스템
중요한 이벤트를 플레이어에게 실시간으로 알림

### 4. 업적 시스템
특정 조건 달성 시 업적 해제 (예: 적 100마리 처치)

### 5. 데이터베이스 시스템
플레이어 활동을 데이터베이스에 저장하여 영구 보관

### 6. AI 시스템
게임 이벤트에 반응하는 AI 동작 구현

## 장점

1. **느슨한 결합**: 시스템 간 직접적인 의존성 없이 통신
2. **확장성**: 새로운 이벤트 타입과 리스너를 쉽게 추가
3. **멀티스레드 지원**: 뮤텍스를 사용한 스레드 안전성
4. **유연한 처리**: 동기/비동기 이벤트 처리 지원
5. **우선순위 제어**: 이벤트 핸들링 순서 제어 가능

## 컴파일 및 실행

```bash
# 컴파일
g++ -std=c++11 examples/GameServer.cpp -o GameServer -pthread

# 실행
./GameServer
```

## 파일 구조

```
GameEventSystem/
├── src/
│   ├── Event.h              # 베이스 이벤트 클래스
│   ├── EventListener.h      # 리스너 인터페이스
│   ├── EventManager.h       # 이벤트 매니저 (싱글톤)
│   └── GameEvents.h         # 게임 특화 이벤트들
├── examples/
│   └── GameServer.cpp       # 사용 예제
└── README.md
```

## 확장 가능성

이 시스템은 다음과 같이 확장할 수 있습니다:

1. **우선순위 큐**: 이벤트 처리 우선순위 지정
2. **이벤트 필터링**: 특정 조건에 맞는 이벤트만 처리
3. **이벤트 기록**: 이벤트 히스토리 저장 및 재생
4. **네트워크 전송**: 이벤트를 다른 서버로 전송
5. **직렬화**: 이벤트를 JSON/Binary로 변환하여 저장/전송

## 성능 고려사항

- 이벤트 매니저는 싱글톤으로 구현되어 전역 접근 가능
- 뮤텍스를 사용하여 스레드 안전성 보장 (성능 트레이드오프 존재)
- 대량의 이벤트 처리 시 큐 방식을 사용하여 성능 최적화
- 이벤트 핸들링 중단 기능으로 불필요한 처리 방지
