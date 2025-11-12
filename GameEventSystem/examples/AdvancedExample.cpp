#include "../src/Event.h"
#include "../src/EventListener.h"
#include "../src/EventManager.h"
#include "../src/GameEvents.h"
#include <iostream>
#include <map>
#include <vector>

// 플레이어 데이터 구조
struct PlayerData {
    int id;
    std::string name;
    float health;
    int level;
    int exp;
    int kills;
    int deaths;

    PlayerData(int playerId, const std::string& playerName)
        : id(playerId), name(playerName), health(100.0f),
          level(1), exp(0), kills(0), deaths(0) {}
};

// 고급 플레이어 관리 시스템
class PlayerManager : public IEventListener {
private:
    std::map<int, PlayerData> players;

public:
    void OnEvent(const Event& event) override {
        switch (event.GetType()) {
            case EventType::PLAYER_JOINED: {
                auto& joinEvent = static_cast<const PlayerJoinedEvent&>(event);
                players.emplace(joinEvent.GetPlayerId(),
                              PlayerData(joinEvent.GetPlayerId(), joinEvent.GetPlayerName()));
                std::cout << "[PlayerManager] 플레이어 등록: "
                          << joinEvent.GetPlayerName() << std::endl;
                break;
            }

            case EventType::PLAYER_LEFT: {
                auto& leaveEvent = static_cast<const PlayerLeftEvent&>(event);
                players.erase(leaveEvent.GetPlayerId());
                std::cout << "[PlayerManager] 플레이어 제거: "
                          << leaveEvent.GetPlayerName() << std::endl;
                break;
            }

            case EventType::PLAYER_DAMAGED: {
                auto& dmgEvent = static_cast<const PlayerDamagedEvent&>(event);
                auto it = players.find(dmgEvent.GetPlayerId());
                if (it != players.end()) {
                    it->second.health = dmgEvent.GetRemainingHealth();

                    // 체력이 0 이하면 사망 이벤트 발생
                    if (it->second.health <= 0) {
                        PlayerDiedEvent deathEvent(
                            dmgEvent.GetPlayerId(),
                            dmgEvent.GetAttackerId(),
                            "전투 중 사망"
                        );
                        EventManager::GetInstance().QueueEvent(
                            std::make_shared<PlayerDiedEvent>(deathEvent)
                        );
                    }
                }
                break;
            }

            case EventType::PLAYER_DIED: {
                auto& deathEvent = static_cast<const PlayerDiedEvent&>(event);
                auto it = players.find(deathEvent.GetPlayerId());
                if (it != players.end()) {
                    it->second.deaths++;
                    it->second.health = 0.0f;
                }

                // 킬러의 킬 수 증가
                auto killerIt = players.find(deathEvent.GetKillerId());
                if (killerIt != players.end()) {
                    killerIt->second.kills++;
                }
                break;
            }

            case EventType::ENEMY_DEFEATED: {
                auto& defeatEvent = static_cast<const EnemyDefeatedEvent&>(event);
                auto it = players.find(defeatEvent.GetPlayerId());
                if (it != players.end()) {
                    it->second.exp += defeatEvent.GetExpGained();

                    // 레벨업 체크
                    int requiredExp = it->second.level * 1000;
                    if (it->second.exp >= requiredExp) {
                        it->second.level++;
                        it->second.exp -= requiredExp;
                        std::cout << "[PlayerManager] " << it->second.name
                                  << " 레벨업! 현재 레벨: " << it->second.level << std::endl;
                    }
                }
                break;
            }

            default:
                break;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_JOINED ||
               type == EventType::PLAYER_LEFT ||
               type == EventType::PLAYER_DAMAGED ||
               type == EventType::PLAYER_DIED ||
               type == EventType::ENEMY_DEFEATED;
    }

    void PrintAllPlayers() const {
        std::cout << "\n=== 현재 접속 중인 플레이어 ===" << std::endl;
        for (const auto& pair : players) {
            const auto& player = pair.second;
            std::cout << "ID: " << player.id
                      << " | 이름: " << player.name
                      << " | 레벨: " << player.level
                      << " | HP: " << player.health
                      << " | 킬: " << player.kills
                      << " | 데스: " << player.deaths
                      << " | EXP: " << player.exp << std::endl;
        }
    }
};

// 전투 로그 시스템
class CombatLogSystem : public IEventListener {
private:
    struct CombatLog {
        int attackerId;
        int victimId;
        float damage;
        std::chrono::system_clock::time_point timestamp;
    };

    std::vector<CombatLog> combatHistory;

public:
    void OnEvent(const Event& event) override {
        if (event.GetType() == EventType::PLAYER_DAMAGED) {
            auto& dmgEvent = static_cast<const PlayerDamagedEvent&>(event);
            CombatLog log{
                dmgEvent.GetAttackerId(),
                dmgEvent.GetPlayerId(),
                dmgEvent.GetDamage(),
                event.GetTimestamp()
            };
            combatHistory.push_back(log);

            std::cout << "[CombatLog] 공격자 " << log.attackerId
                      << " -> 피해자 " << log.victimId
                      << " | 데미지: " << log.damage << std::endl;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::PLAYER_DAMAGED;
    }

    void PrintCombatHistory() const {
        std::cout << "\n=== 전투 기록 ===" << std::endl;
        for (const auto& log : combatHistory) {
            std::cout << "공격자 " << log.attackerId
                      << " -> 피해자 " << log.victimId
                      << " | 데미지: " << log.damage << std::endl;
        }
    }
};

// 보상 시스템
class RewardSystem : public IEventListener {
private:
    std::map<int, int> playerGold;

public:
    void OnEvent(const Event& event) override {
        if (event.GetType() == EventType::ENEMY_DEFEATED) {
            auto& defeatEvent = static_cast<const EnemyDefeatedEvent&>(event);
            int playerId = defeatEvent.GetPlayerId();
            int goldReward = 50; // 적 처치 시 50 골드

            playerGold[playerId] += goldReward;
            std::cout << "[RewardSystem] 플레이어 " << playerId
                      << "가 " << goldReward << " 골드를 획득했습니다. "
                      << "(총: " << playerGold[playerId] << ")" << std::endl;
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::ENEMY_DEFEATED;
    }
};

// 조건부 이벤트 발생 시스템
class ConditionalEventSystem : public IEventListener {
private:
    int consecutiveKills = 0;

public:
    void OnEvent(const Event& event) override {
        if (event.GetType() == EventType::ENEMY_DEFEATED) {
            consecutiveKills++;

            // 연속 킬에 따른 특별 메시지
            if (consecutiveKills == 3) {
                std::cout << "[특별 이벤트] 킬링 스프리! (3연속 처치)" << std::endl;
            } else if (consecutiveKills == 5) {
                std::cout << "[특별 이벤트] 램페이지! (5연속 처치)" << std::endl;
            } else if (consecutiveKills == 10) {
                std::cout << "[특별 이벤트] 갓라이크! (10연속 처치)" << std::endl;
            }
        } else if (event.GetType() == EventType::PLAYER_DIED) {
            consecutiveKills = 0; // 사망 시 연속 킬 초기화
        }
    }

    bool CanHandle(EventType type) const override {
        return type == EventType::ENEMY_DEFEATED ||
               type == EventType::PLAYER_DIED;
    }
};

// 고급 예제 메인
int main() {
    std::cout << "===== 고급 게임 이벤트 시스템 예제 =====" << std::endl << std::endl;

    EventManager& eventManager = EventManager::GetInstance();

    // 시스템 생성
    PlayerManager playerManager;
    CombatLogSystem combatLog;
    RewardSystem rewardSystem;
    ConditionalEventSystem conditionalEvents;

    // 리스너 등록
    eventManager.Subscribe(EventType::PLAYER_JOINED, &playerManager);
    eventManager.Subscribe(EventType::PLAYER_LEFT, &playerManager);
    eventManager.Subscribe(EventType::PLAYER_DAMAGED, &playerManager);
    eventManager.Subscribe(EventType::PLAYER_DAMAGED, &combatLog);
    eventManager.Subscribe(EventType::PLAYER_DIED, &playerManager);
    eventManager.Subscribe(EventType::PLAYER_DIED, &conditionalEvents);
    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &playerManager);
    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &rewardSystem);
    eventManager.Subscribe(EventType::ENEMY_DEFEATED, &conditionalEvents);

    std::cout << "--- 플레이어들이 입장합니다 ---\n" << std::endl;

    // 플레이어 입장
    PlayerJoinedEvent p1(1, "전사킹");
    PlayerJoinedEvent p2(2, "마법사퀸");
    PlayerJoinedEvent p3(3, "힐러잭");

    eventManager.TriggerEvent(p1);
    eventManager.TriggerEvent(p2);
    eventManager.TriggerEvent(p3);

    playerManager.PrintAllPlayers();

    std::cout << "\n--- 전투 시작! ---\n" << std::endl;

    // 적 10마리 처치 (레벨업 및 보상 테스트)
    for (int i = 1; i <= 10; i++) {
        EnemyDefeatedEvent enemyDef(i, 1, 300); // 플레이어 1이 적 처치, 300 경험치
        eventManager.TriggerEvent(enemyDef);
    }

    std::cout << "\n--- PvP 전투 ---\n" << std::endl;

    // 플레이어 간 전투
    PlayerDamagedEvent dmg1(2, 1, 30.0f, 70.0f);
    eventManager.TriggerEvent(dmg1);

    PlayerDamagedEvent dmg2(2, 1, 50.0f, 20.0f);
    eventManager.TriggerEvent(dmg2);

    PlayerDamagedEvent dmg3(2, 1, 25.0f, -5.0f); // 사망
    eventManager.TriggerEvent(dmg3);

    // 큐에 있는 사망 이벤트 처리
    eventManager.ProcessEvents();

    std::cout << std::endl;
    playerManager.PrintAllPlayers();

    std::cout << "\n--- 플레이어 퇴장 ---\n" << std::endl;

    PlayerLeftEvent leave(2, "마법사퀸", "사망 후 퇴장");
    eventManager.TriggerEvent(leave);

    playerManager.PrintAllPlayers();
    combatLog.PrintCombatHistory();

    // 정리
    eventManager.ClearAllListeners();

    std::cout << "\n===== 고급 예제 종료 =====" << std::endl;

    return 0;
}
