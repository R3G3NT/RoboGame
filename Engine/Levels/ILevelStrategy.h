#ifndef I_LEVEL_STRATEGY_H_
#define I_LEVEL_STRATEGY_H_

#include "LevelData.h"

class ILevelStrategy {
public:
    virtual ~ILevelStrategy() = default;

    // Проверяет, остались ли ещё уровни.
    virtual bool HasNextLevel() const = 0;

    // Возвращает следующий уровень.
    virtual LevelData GetNextLevel() = 0;

    // Возвращает прогресс стратегии.
    virtual int GetProgress() const = 0;

    // Восстанавливает прогресс стратегии.
    virtual void SetProgress(int progress) = 0;
};

#endif