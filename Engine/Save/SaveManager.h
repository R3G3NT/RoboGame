#ifndef SAVE_MANAGER_H_
#define SAVE_MANAGER_H_

#include "GameSave.h"

#include <string>

class SaveManager {
public:
    static void Save(const GameSave& save, const std::string& filename);

    static GameSave Load(const std::string& filename);
};

#endif