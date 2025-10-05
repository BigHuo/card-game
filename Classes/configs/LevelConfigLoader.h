#pragma once
#include <vector>
#include <string>
#include "models/CardModel.h"

class LevelConfigLoader {
public:
    static std::vector<CardModel*> loadPlayfield(const std::string& jsonPath); //解析主牌区
    static std::vector<CardModel*> loadStack(const std::string& jsonPath);     //解析底牌区
};
