//游戏主场景，创建图层和控制器
#include "GameScene.h"
#include "controllers/GameController.h"
#include "SimpleAudioEngine.h"
#include <MainMenuScene.h>

USING_NS_CC;

//创建GameScene场景对象
Scene* GameScene::createScene(const std::string& levelPath) {
    auto scene = new GameScene();
    if (scene && scene->init(levelPath)) {
        scene->autorelease();
        return scene;
    }
    CC_SAFE_DELETE(scene);
    return nullptr;
}

//初始化游戏场景内容
bool GameScene::init(const std::string& levelPath) {
    if (!Scene::init()) return false;

    _levelPath = levelPath;

    auto layer = Layer::create();
    this->addChild(layer);

    //添加背景图
    auto bg = Sprite::create("background.jpg");
    bg->setPosition(Vec2(MainMenuScene::visibleSize.width / 2, MainMenuScene::visibleSize.height / 2));
    bg->setAnchorPoint(Vec2(0.5, 0.5));
    layer->addChild(bg, -1);

    //判断是否是教程关卡
    GameMode mode = (levelPath == "levels/level.json") ? GameMode::Tutorial : GameMode::Normal;
   
    //创建GameController控制器，启动游戏逻辑
    auto controller = new GameController(layer, mode);
    controller->startGame(_levelPath);

    return true;
}

//关闭游戏
void GameScene::menuCloseCallback(Ref* pSender)
{
    Director::getInstance()->end();
}
