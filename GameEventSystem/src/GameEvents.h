#pragma once
#include "Event.h"
#include <string>

// 플레이어 관련 이벤트
class PlayerJoinedEvent : public Event {
private:
    int playerId;
    std::string playerName;

public:
    PlayerJoinedEvent(int id, const std::string& name)
        : Event(EventType::PLAYER_JOINED), playerId(id), playerName(name) {}

    int GetPlayerId() const { return playerId; }
    std::string GetPlayerName() const { return playerName; }

    std::string ToString() const override {
        return "PlayerJoinedEvent[id=" + std::to_string(playerId) +
               ", name=" + playerName + "]";
    }
};

class PlayerLeftEvent : public Event {
private:
    int playerId;
    std::string playerName;
    std::string reason;

public:
    PlayerLeftEvent(int id, const std::string& name, const std::string& leaveReason)
        : Event(EventType::PLAYER_LEFT), playerId(id), playerName(name), reason(leaveReason) {}

    int GetPlayerId() const { return playerId; }
    std::string GetPlayerName() const { return playerName; }
    std::string GetReason() const { return reason; }

    std::string ToString() const override {
        return "PlayerLeftEvent[id=" + std::to_string(playerId) +
               ", name=" + playerName + ", reason=" + reason + "]";
    }
};

// 전투 관련 이벤트
class PlayerDamagedEvent : public Event {
private:
    int playerId;
    int attackerId;
    float damage;
    float remainingHealth;

public:
    PlayerDamagedEvent(int victim, int attacker, float dmg, float health)
        : Event(EventType::PLAYER_DAMAGED),
          playerId(victim), attackerId(attacker),
          damage(dmg), remainingHealth(health) {}

    int GetPlayerId() const { return playerId; }
    int GetAttackerId() const { return attackerId; }
    float GetDamage() const { return damage; }
    float GetRemainingHealth() const { return remainingHealth; }

    std::string ToString() const override {
        return "PlayerDamagedEvent[player=" + std::to_string(playerId) +
               ", attacker=" + std::to_string(attackerId) +
               ", damage=" + std::to_string(damage) +
               ", health=" + std::to_string(remainingHealth) + "]";
    }
};

class PlayerHealedEvent : public Event {
private:
    int playerId;
    float healAmount;
    float newHealth;

public:
    PlayerHealedEvent(int id, float heal, float health)
        : Event(EventType::PLAYER_HEALED),
          playerId(id), healAmount(heal), newHealth(health) {}

    int GetPlayerId() const { return playerId; }
    float GetHealAmount() const { return healAmount; }
    float GetNewHealth() const { return newHealth; }

    std::string ToString() const override {
        return "PlayerHealedEvent[player=" + std::to_string(playerId) +
               ", heal=" + std::to_string(healAmount) +
               ", health=" + std::to_string(newHealth) + "]";
    }
};

class PlayerDiedEvent : public Event {
private:
    int playerId;
    int killerId;
    std::string deathCause;

public:
    PlayerDiedEvent(int victim, int killer, const std::string& cause)
        : Event(EventType::PLAYER_DIED),
          playerId(victim), killerId(killer), deathCause(cause) {}

    int GetPlayerId() const { return playerId; }
    int GetKillerId() const { return killerId; }
    std::string GetDeathCause() const { return deathCause; }

    std::string ToString() const override {
        return "PlayerDiedEvent[player=" + std::to_string(playerId) +
               ", killer=" + std::to_string(killerId) +
               ", cause=" + deathCause + "]";
    }
};

// 아이템 관련 이벤트
class ItemPickedEvent : public Event {
private:
    int playerId;
    int itemId;
    std::string itemName;

public:
    ItemPickedEvent(int player, int item, const std::string& name)
        : Event(EventType::ITEM_PICKED),
          playerId(player), itemId(item), itemName(name) {}

    int GetPlayerId() const { return playerId; }
    int GetItemId() const { return itemId; }
    std::string GetItemName() const { return itemName; }

    std::string ToString() const override {
        return "ItemPickedEvent[player=" + std::to_string(playerId) +
               ", item=" + itemName + "]";
    }
};

class ItemDroppedEvent : public Event {
private:
    int playerId;
    int itemId;
    std::string itemName;
    float posX, posY;

public:
    ItemDroppedEvent(int player, int item, const std::string& name, float x, float y)
        : Event(EventType::ITEM_DROPPED),
          playerId(player), itemId(item), itemName(name), posX(x), posY(y) {}

    int GetPlayerId() const { return playerId; }
    int GetItemId() const { return itemId; }
    std::string GetItemName() const { return itemName; }
    float GetPosX() const { return posX; }
    float GetPosY() const { return posY; }

    std::string ToString() const override {
        return "ItemDroppedEvent[player=" + std::to_string(playerId) +
               ", item=" + itemName + ", pos=(" + std::to_string(posX) +
               "," + std::to_string(posY) + ")]";
    }
};

// 적 관련 이벤트
class EnemySpawnedEvent : public Event {
private:
    int enemyId;
    std::string enemyType;
    float posX, posY;

public:
    EnemySpawnedEvent(int id, const std::string& type, float x, float y)
        : Event(EventType::ENEMY_SPAWNED),
          enemyId(id), enemyType(type), posX(x), posY(y) {}

    int GetEnemyId() const { return enemyId; }
    std::string GetEnemyType() const { return enemyType; }
    float GetPosX() const { return posX; }
    float GetPosY() const { return posY; }

    std::string ToString() const override {
        return "EnemySpawnedEvent[id=" + std::to_string(enemyId) +
               ", type=" + enemyType + ", pos=(" + std::to_string(posX) +
               "," + std::to_string(posY) + ")]";
    }
};

class EnemyDefeatedEvent : public Event {
private:
    int enemyId;
    int playerId;
    int expGained;

public:
    EnemyDefeatedEvent(int enemy, int player, int exp)
        : Event(EventType::ENEMY_DEFEATED),
          enemyId(enemy), playerId(player), expGained(exp) {}

    int GetEnemyId() const { return enemyId; }
    int GetPlayerId() const { return playerId; }
    int GetExpGained() const { return expGained; }

    std::string ToString() const override {
        return "EnemyDefeatedEvent[enemy=" + std::to_string(enemyId) +
               ", player=" + std::to_string(playerId) +
               ", exp=" + std::to_string(expGained) + "]";
    }
};

// 게임 상태 이벤트
class GameStartedEvent : public Event {
private:
    std::string gameMode;
    int maxPlayers;

public:
    GameStartedEvent(const std::string& mode, int players)
        : Event(EventType::GAME_STARTED),
          gameMode(mode), maxPlayers(players) {}

    std::string GetGameMode() const { return gameMode; }
    int GetMaxPlayers() const { return maxPlayers; }

    std::string ToString() const override {
        return "GameStartedEvent[mode=" + gameMode +
               ", maxPlayers=" + std::to_string(maxPlayers) + "]";
    }
};

class GameEndedEvent : public Event {
private:
    int winnerId;
    std::string endReason;

public:
    GameEndedEvent(int winner, const std::string& reason)
        : Event(EventType::GAME_ENDED),
          winnerId(winner), endReason(reason) {}

    int GetWinnerId() const { return winnerId; }
    std::string GetEndReason() const { return endReason; }

    std::string ToString() const override {
        return "GameEndedEvent[winner=" + std::to_string(winnerId) +
               ", reason=" + endReason + "]";
    }
};
