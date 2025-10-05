#pragma once
#include "cocos2d.h"

std::string GBKToUTF8(const std::string& strGBK);//编码转换函数，支持中文

class MainMenuScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init();               //初始化函数

    static cocos2d::Size visibleSize;  //屏幕尺寸
    static cocos2d::Vec2 origin;       //屏幕原点

    CREATE_FUNC(MainMenuScene);//宏定义创建MainMenuScene实例并自动调用init()
};
