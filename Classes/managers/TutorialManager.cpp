#include "TutorialManager.h"
#include "controllers/GameController.h"
#include "ui/UIText.h"
#include <MainMenuScene.h>

USING_NS_CC;

TutorialManager::TutorialManager(GameController* controller)
    : _controller(controller) {
}

void TutorialManager::startTutorial() {
    _step = 0;
    showname();
    advanceStep();
}

//教程步骤推进函数
void TutorialManager::advanceStep() {
    ++_step;

    switch (_step) {
    case 1: showStep1(); break;
    case 2: showStep2(); break;
    case 3: showStep3(); break;
    case 4: showStep4(); break;
    case 5: showStep5(); break;
    case 6: showStep6(); break;
    case 7: showStep7(); break;
    case 8: showStep8(); break;
    case 9: showStep9(); break;
    case 10: showStep10(); break;
    default: break;
    }
}

//区域提示
void TutorialManager::showname() {
    showHint_Fixed("主牌区", Vec2(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height / 2 - 50),100);
    showHint_Fixed("手牌区", Vec2(MainMenuScene::visibleSize.width / 2 + 200, MainMenuScene::visibleSize.height / 4 + 100), 100);
    showHint_Fixed("备用牌区", Vec2(MainMenuScene::visibleSize.width / 2 -300, MainMenuScene::visibleSize.height / 4 + 100), 100);
}

//教程步骤
void TutorialManager::showStep1() {
    Rect area(750 - 182 / 2, 600 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("点击卡牌开始游戏", hintPos, area);
}
void TutorialManager::showStep2() {
    Rect area(350 - 182 / 2, 600 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("与手牌区相差1才能消除", hintPos, area);
}
void TutorialManager::showStep3() {
    Rect area(750 - 182 / 2, 600 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("跟着提示继续游戏", hintPos, area);
}
void TutorialManager::showStep4() {
    Rect area(800 - 182 / 2, 800 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("跟着提示继续游戏", hintPos, area);
}
void TutorialManager::showStep5() {
    Rect area(250 - 182 / 2, 400 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("没有匹配的牌了\n使用备用牌区吧", hintPos, area);
}
void TutorialManager::showStep6() {
    Rect area(850 - 182 / 2, 1000 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("跟着提示继续游戏", hintPos, area);
}
void TutorialManager::showStep7() {
    Rect area(980 - 128 / 2, 100 - 128 / 2, 128, 128);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("这样似乎行不通\n可以点击返回哦", hintPos, area);
}
void TutorialManager::showStep8() {
    Rect area(300 - 182 / 2, 800 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("换一条路试试", hintPos, area);
}
void TutorialManager::showStep9() {
    Rect area(250 - 182 / 2, 1000 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("就快成功了", hintPos, area);
}
void TutorialManager::showStep10() {
    Rect area(850 - 182 / 2, 1000 + 580 - 282 / 2, 182, 282);
    Vec2 hintPos(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height - 200);
    showStepWithMask("最后一步", hintPos, area);
}

//固定显示区域提示
void TutorialManager::showHint_Fixed(const std::string& text,Vec2 pos , int size) {
    auto label = ui::Text::create(GBKToUTF8(text), "fonts/Love.ttf", size);
    label->setPosition(pos);
    _controller->getLayer()->addChild(label, 100);
}

//清除显示每步教程提醒
void TutorialManager::showHint(const std::string& text, Vec2 pos, int size) {
    if (_hintLabel) {
        _hintLabel->removeFromParent();
        _hintLabel = nullptr;
    }
    _hintLabel = ui::Text::create(GBKToUTF8(text), "fonts/Love.ttf", size);
    _hintLabel->setPosition(pos);
    _controller->getLayer()->addChild(_hintLabel, 100);
}

//教程系统的核心控制函数
void TutorialManager::showStepWithMask(const std::string& hintText, const cocos2d::Vec2& hintPos, const cocos2d::Rect& targetArea) {
    //1. 显示提示文字
    showHint(hintText, hintPos, 100);

    //2. 创建遮罩层
    auto darkLayer = LayerColor::create(Color4B(0, 0, 0, 180));
    darkLayer->setContentSize(Director::getInstance()->getVisibleSize());
    darkLayer->setPosition(Vec2::ZERO);

    //3. 创建挖洞区域
    auto stencil = DrawNode::create();
    stencil->drawSolidRect(targetArea.origin, targetArea.origin + targetArea.size, Color4F(1, 1, 1, 1));
    //返回按钮也可点击
    Rect returnArea(100 - 128 / 2, 100 - 128 / 2, 128, 128);
    stencil->drawSolidRect(returnArea.origin, returnArea.origin + returnArea.size, Color4F(1, 1, 1, 1));
    auto clipper = ClippingNode::create(stencil);
    clipper->setInverted(true);
    clipper->setAlphaThreshold(0.05f);
    clipper->addChild(darkLayer);
    _controller->getLayer()->addChild(clipper, 98, "TutorialMask");

    //4.高亮边框
    auto drawNode = DrawNode::create();
    drawNode->drawRect(targetArea.origin, targetArea.origin + targetArea.size, Color4F(1, 1, 0, 1));
    _controller->getLayer()->addChild(drawNode, 99);

    //5.触摸监听创建
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    //6.触摸监听实现
    listener->onTouchBegan = [this, clipper, drawNode, targetArea, returnArea](Touch* touch, Event* event) {
        Vec2 location = touch->getLocation();
        //点击在当前教程规定区域内,移除遮罩，进入下一步
        if (targetArea.containsPoint(location)) {
            clipper->removeFromParent();
            drawNode->removeFromParent();
            _controller->getLayer()->scheduleOnce([this](float) {
                advanceStep();//进入下一步引导
                }, 0.5f, "TutorialAdvance");
            return true;
        
        }
       //点击返回区域，不吞掉事件，让返回按钮接收到点击
        if (returnArea.containsPoint(location)) {
            return false; 
        }
        //吞掉其他区域点击
        return true;
        };

    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, clipper);
}
