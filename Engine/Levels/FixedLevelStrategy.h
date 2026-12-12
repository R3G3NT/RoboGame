#ifndef FIXED_LEVEL_STRATEGY_H_
#define FIXED_LEVEL_STRATEGY_H_

#include "ILevelStrategy.h"

#include <string>
#include <vector>

class FixedLevelStrategy : public ILevelStrategy {
private:
    std::vector<std::string> level_files;
    int current_level = 0;

public:
    FixedLevelStrategy(const std::vector<std::string>& level_files);

    bool HasNextLevel() const override;

    LevelData GetNextLevel() override;

    int GetProgress() const override;

    void SetProgress(int progress) override;
};

#endif