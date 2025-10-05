#pragma once
#include "cocos2d.h"
#include <string>
#include "ui/UIText.h"


class GameController;

class TutorialManager {
public:
    TutorialManager(GameController* controller);

    void startTutorial();                   
    void showHint_Fixed(const std::string& text, cocos2d::Vec2 pos, int size);//固定显示区域
    void showHint(const std::string& text,cocos2d::Vec2 pos, int size);       //清除显示提示
    void showname();    //显示区域名字
    void  advanceStep();//步骤推进器
    void showStep1();                         
    void showStep2(); 
    void showStep3();
    void showStep4();
    void showStep5();
    void showStep6();
    void showStep7();
    void showStep8();
    void showStep9();
    void showStep10();
    void showStepWithMask(const std::string& hintText, const cocos2d::Vec2& hintPos, const cocos2d::Rect& targetArea);
private:
    GameController* _controller;              // 游戏控制器
    int _step = 0;                            // 当前步骤
    cocos2d::ui::Text* _hintLabel = nullptr;  // 提示标签
};
