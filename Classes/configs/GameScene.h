#pragma once
#include "cocos2d.h"
#include <string>

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene(const std::string& levelPath);
    virtual bool init(const std::string& levelPath);

    void menuCloseCallback(cocos2d::Ref* pSender);
private:
    std::string _levelPath;//关卡配置文件路径
};
