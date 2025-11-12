#include "../src/Event.h"
#include "../src/EventListener.h"
#include "../src/EventManager.h"
#include "../src/GameEvents.h"
#include <iostream>
#include <thread>
#include <chrono>

// 로깅 시스템 - 모든 이벤트를 로그로 기록
class LoggingSystem : public IEventListener {
public:
    void OnEvent(const Event& event) override {
        std::cout << "[LOG] " << event.ToString() << std::endl;
    }

    bool CanHandle(EventType type) const override {
        return true; // 모든 이벤트 타입 처리
    }
};

// 통계 시스템 - 플레이어 통계 추적
class StatisticsSystem : public IEventListener {
private:
    int totalKills = 0;
    int totalDeaths = 0;
    int totalDamage = 0;

public:
    void OnEvent(const Event& event) override {
        switch (event.GetType()) {
            case EventType::PLAYER_DAMAGED: {
                auto& damageEvent = static_cast<const PlayerDamagedEvent&>(event);
                totalDamage += static_cast<int>(damageEvent.GetDamage());
                break;
            }
            case EventType::PLAYER_DIED: {
                totalDeaths++;
                break;
            }
            case EventType::ENEMY_DEFEATED: {
                totalKills++;
                break;
            }
            default:
                break;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_DAMAGED ||
               type == EventType::PLAYER_DIED ||
               type == EventType::ENEMY_DEFEATED;
    }

    void PrintStats() const {
        std::cout << "\n=== 게임 통계 ===" << std::endl;
        std::cout << "총 킬: " << totalKills << std::endl;
        std::cout << "총 데스: " << totalDeaths << std::endl;
        std::cout << "총 데미지: " << totalDamage << std::endl;
    }
};

// 알림 시스템 - 중요 이벤트를 플레이어에게 알림
class NotificationSystem : public IEventListener {
public:
    void OnEvent(const Event& event) override {
        switch (event.GetType()) {
            case EventType::PLAYER_JOINED: {
                auto& joinEvent = static_cast<const PlayerJoinedEvent&>(event);
                std::cout << "[알림] " << joinEvent.GetPlayerName()
                          << "님이 게임에 참가했습니다!" << std::endl;
                break;
            }
            case EventType::PLAYER_LEFT: {
                auto& leaveEvent = static_cast<const PlayerLeftEvent&>(event);
                std::cout << "[알림] " << leaveEvent.GetPlayerName()
                          << "님이 게임을 떠났습니다. (사유: "
                          << leaveEvent.GetReason() << ")" << std::endl;
                break;
            }
            case EventType::PLAYER_DIED: {
                auto& deathEvent = static_cast<const PlayerDiedEvent&>(event);
                std::cout << "[알림] 플레이어 " << deathEvent.GetPlayerId()
                          << "가 사망했습니다! 원인: "
                          << deathEvent.GetDeathCause() << std::endl;
                break;
            }
            case EventType::GAME_STARTED: {
                auto& startEvent = static_cast<const GameStartedEvent&>(event);
                std::cout << "[알림] 게임 시작! 모드: " << startEvent.GetGameMode() << std::endl;
                break;
            }
            case EventType::GAME_ENDED: {
                auto& endEvent = static_cast<const GameEndedEvent&>(event);
                std::cout << "[알림] 게임 종료! 승자: " << endEvent.GetWinnerId() << std::endl;
                break;
            }
            default:
                break;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_JOINED ||
               type == EventType::PLAYER_LEFT ||
               type == EventType::PLAYER_DIED ||
               type == EventType::GAME_STARTED ||
               type == EventType::GAME_ENDED;
    }
};

// 업적 시스템 - 특정 조건 달성 시 업적 해제
class AchievementSystem : public IEventListener {
private:
    int enemiesKilled = 0;

public:
    void OnEvent(const Event& event) override {
        if (event.GetType() == EventType::ENEMY_DEFEATED) {
            enemiesKilled++;

            if (enemiesKilled == 10) {
                std::cout << "[업적 달성] '초보 헌터' - 적 10마리 처치!" << std::endl;
            } else if (enemiesKilled == 50) {
                std::cout << "[업적 달성] '베테랑 헌터' - 적 50마리 처치!" << std::endl;
            } else if (enemiesKilled == 100) {
                std::cout << "[업적 달성] '전설의 헌터' - 적 100마리 처치!" << std::endl;
            }
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::ENEMY_DEFEATED;
    }
};

// 데이터베이스 시스템 - 이벤트를 데이터베이스에 저장 (시뮬레이션)
class DatabaseSystem : public IEventListener {
public:
    void OnEvent(const Event& event) override {
        // 실제로는 데이터베이스에 저장하지만, 여기서는 시뮬레이션
        if (event.GetType() == EventType::PLAYER_JOINED ||
            event.GetType() == EventType::PLAYER_LEFT) {
            std::cout << "[DB] 플레이어 데이터 저장 중..." << std::endl;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_JOINED ||
               type == EventType::PLAYER_LEFT;
    }
};

// 게임 서버 시뮬레이션
int main() {
    std::cout << "===== 게임 서버 이벤트 시스템 데모 =====" << std::endl << std::endl;

    // 이벤트 매니저 획득
    EventManager& eventManager = EventManager::GetInstance();

    // 시스템들 생성
    LoggingSystem loggingSystem;
    StatisticsSystem statsSystem;
    NotificationSystem notificationSystem;
    AchievementSystem achievementSystem;
    DatabaseSystem databaseSystem;

    // 리스너 등록
    eventManager.Subscribe(EventType::PLAYER_JOINED, &loggingSystem);
    eventManager.Subscribe(EventType::PLAYER_JOINED, &notificationSystem);
    eventManager.Subscribe(EventType::PLAYER_JOINED, &databaseSystem);

    eventManager.Subscribe(EventType::PLAYER_LEFT, &loggingSystem);
    eventManager.Subscribe(EventType::PLAYER_LEFT, &notificationSystem);
    eventManager.Subscribe(EventType::PLAYER_LEFT, &databaseSystem);

    eventManager.Subscribe(EventType::PLAYER_DAMAGED, &loggingSystem);
    eventManager.Subscribe(EventType::PLAYER_DAMAGED, &statsSystem);

    eventManager.Subscribe(EventType::PLAYER_DIED, &loggingSystem);
    eventManager.Subscribe(EventType::PLAYER_DIED, &notificationSystem);
    eventManager.Subscribe(EventType::PLAYER_DIED, &statsSystem);

    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &loggingSystem);
    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &statsSystem);
    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &achievementSystem);

    eventManager.Subscribe(EventType::GAME_STARTED, &loggingSystem);
    eventManager.Subscribe(EventType::GAME_STARTED, &notificationSystem);

    eventManager.Subscribe(EventType::GAME_ENDED, &loggingSystem);
    eventManager.Subscribe(EventType::GAME_ENDED, &notificationSystem);

    eventManager.Subscribe(EventType::ITEM_PICKED, &loggingSystem);

    std::cout << "\n--- 게임 시작 ---\n" << std::endl;

    // 게임 시작 이벤트 (동기)
    GameStartedEvent gameStart("팀 데스매치", 10);
    eventManager.TriggerEvent(gameStart);

    std::cout << "\n--- 플레이어 입장 ---\n" << std::endl;

    // 플레이어 입장 이벤트 (동기)
    PlayerJoinedEvent player1Join(1, "용사123");
    eventManager.TriggerEvent(player1Join);

    PlayerJoinedEvent player2Join(2, "마법사456");
    eventManager.TriggerEvent(player2Join);

    std::cout << "\n--- 전투 시작 ---\n" << std::endl;

    // 적 생성 (비동기 큐)
    for (int i = 1; i <= 15; i++) {
        auto enemySpawn = std::make_shared<EnemySpawnedEvent>(
            i, "고블린", rand() % 100, rand() % 100
        );
        eventManager.QueueEvent(enemySpawn);
    }

    // 큐 처리
    eventManager.ProcessEvents();

    std::cout << "\n--- 전투 진행 ---\n" << std::endl;

    // 전투 이벤트들
    PlayerDamagedEvent damage1(1, 2, 25.0f, 75.0f);
    eventManager.TriggerEvent(damage1);

    PlayerHealedEvent heal1(1, 15.0f, 90.0f);
    eventManager.TriggerEvent(heal1);

    // 적 처치 (업적 시스템 테스트)
    for (int i = 1; i <= 15; i++) {
        EnemyDefeatedEvent enemyDef(i, 1, 100);
        eventManager.TriggerEvent(enemyDef);
    }

    std::cout << "\n--- 아이템 획득 ---\n" << std::endl;

    ItemPickedEvent itemPick(1, 101, "체력 포션");
    eventManager.TriggerEvent(itemPick);

    std::cout << "\n--- 플레이어 사망 ---\n" << std::endl;

    PlayerDamagedEvent fatalDamage(2, 1, 100.0f, 0.0f);
    eventManager.TriggerEvent(fatalDamage);

    PlayerDiedEvent playerDeath(2, 1, "과도한 데미지");
    eventManager.TriggerEvent(playerDeath);

    std::cout << "\n--- 플레이어 퇴장 ---\n" << std::endl;

    PlayerLeftEvent player2Leave(2, "마법사456", "사망");
    eventManager.TriggerEvent(player2Leave);

    std::cout << "\n--- 게임 종료 ---\n" << std::endl;

    GameEndedEvent gameEnd(1, "모든 적 처치");
    eventManager.TriggerEvent(gameEnd);

    // 통계 출력
    std::cout << std::endl;
    statsSystem.PrintStats();

    // 정리
    eventManager.ClearAllListeners();

    std::cout << "\n===== 데모 종료 =====" << std::endl;

    return 0;
}
